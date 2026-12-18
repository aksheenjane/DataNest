#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// DataNest: ESP32 local wireless storage with a browser file manager.
// The ESP32 creates its own Wi-Fi hotspot; no internet is required.

const char* AP_SSID = "DataNest";
const char* AP_PASSWORD = "DataNest123"; // Change before use; minimum 8 characters.

constexpr uint8_t SD_CS = 5;
constexpr uint8_t SD_SCK = 18;
constexpr uint8_t SD_MISO = 19;
constexpr uint8_t SD_MOSI = 23;
constexpr int OLED_SDA = 21;
constexpr int OLED_SCL = 22;
constexpr uint8_t OLED_ADDRESS = 0x3C;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
WebServer server(80);
bool oledReady = false;
bool sdReady = false;
File uploadFile;
String uploadError;

const char PAGE[] PROGMEM = R"HTML(
<!doctype html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>DataNest</title>
<style>
body{font-family:Arial;margin:0;background:#f2f4f8;color:#172033}
header{background:#202d5a;color:white;text-align:center;padding:20px}
main{max-width:720px;margin:20px auto;padding:0 12px}
section{background:white;padding:18px;margin:14px 0;border-radius:10px}
button,a{background:#263d83;color:white;border:0;border-radius:6px;padding:9px 12px;text-decoration:none;cursor:pointer}
.danger{background:#a32b38}li{padding:10px 0;border-bottom:1px solid #ddd;overflow-wrap:anywhere}
</style></head><body><header><h1>DataNest</h1>Local wireless storage</header>
<main><section><h3>Storage</h3><p id="storage">Loading...</p><button onclick="refresh()">Refresh</button></section>
<section><h3>Upload file</h3><form id="form"><input type="file" id="file" required>
<button>Upload to DataNest</button></form><p id="status"></p></section>
<section><h3>Stored files</h3><ul id="files">Loading...</ul></section></main>
<script>
async function refresh(){
 try{
  let r=await fetch('/api/files');if(!r.ok)throw Error(await r.text());let d=await r.json();
  document.getElementById('storage').textContent=`${d.usedMB} MB used / ${d.totalMB} MB total / ${d.freeMB} MB free`;
  let ul=document.getElementById('files');ul.innerHTML='';
  if(!d.files.length){ul.textContent='No files stored.';return;}
  d.files.forEach(f=>{
   let li=document.createElement('li'),name=document.createElement('span');
   name.textContent=`${f.name} (${f.size} bytes) `;
   let a=document.createElement('a');a.href='/download?file='+encodeURIComponent(f.path);a.textContent='Download';
   let b=document.createElement('button');b.className='danger';b.textContent='Delete';
   b.onclick=async()=>{if(confirm('Delete '+f.name+'?')){let x=await fetch('/delete',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({file:f.path})});if(!x.ok)alert(await x.text());refresh();}};
   li.append(name,a,' ',b);ul.append(li);
  });
 }catch(e){document.getElementById('files').textContent=e.message;}
}
document.getElementById('form').onsubmit=async e=>{
 e.preventDefault();let f=document.getElementById('file').files[0];if(!f)return;
 let data=new FormData();data.append('file',f,f.name);let s=document.getElementById('status');s.textContent='Uploading...';
 try{let r=await fetch('/upload',{method:'POST',body:data});s.textContent=r.ok?'Upload complete.':('Upload failed: '+await r.text());document.getElementById('file').value='';refresh();}
 catch(err){s.textContent='Upload failed: '+err.message;}
};
refresh();
</script></body></html>
)HTML";

void showOLED(String a, String b="", String c="") {
  if (!oledReady) return;
  display.clearDisplay(); display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE); display.setCursor(0,0);
  display.println(a); display.println(b); display.println(c); display.display();
}

uint64_t usedBytesIn(File dir) {
  uint64_t total=0;
  while (true) {
    File entry=dir.openNextFile();
    if (!entry) break;
    if (entry.isDirectory()) total += usedBytesIn(entry);
    else total += entry.size();
    entry.close();
  }
  return total;
}

String jsonEscape(String s) {
  s.replace("\\","\\\\"); s.replace("\"","\\\"");
  return s;
}

void appendFileList(File dir, String parent, String &out) {
  while (true) {
    File entry=dir.openNextFile();
    if (!entry) break;
    String name=String(entry.name());
    String path=parent+name;
    if (entry.isDirectory()) appendFileList(entry,path+"/",out);
    else {
      if (out.length()) out += ",";
      out += "{\"name\":\""+jsonEscape(name)+"\",\"path\":\""+jsonEscape(path)+"\",\"size\":"+String((uint32_t)entry.size())+"}";
    }
    entry.close();
  }
}

String safeBasename(String name) {
  name.replace("\\","/");
  int p=name.lastIndexOf('/');
  if(p>=0) name=name.substring(p+1);
  name.replace("..","");
  name.replace("\r",""); name.replace("\n","");
  name.trim();
  return name;
}

void handleRoot() { server.send_P(200,"text/html",PAGE); }

void handleFiles() {
  if(!sdReady){server.send(503,"application/json","{\"error\":\"SD card unavailable\"}");return;}
  uint64_t total=SD.cardSize();
  File root=SD.open("/");
  uint64_t used=root?usedBytesIn(root):0;
  if(root) root.close();
  uint64_t freeSpace=total>used?total-used:0;
  String json="{\"totalMB\":"+String((uint32_t)(total/1048576ULL));
  json+=",\"usedMB\":"+String((uint32_t)(used/1048576ULL));
  json+=",\"freeMB\":"+String((uint32_t)(freeSpace/1048576ULL))+",\"files\":[";
  root=SD.open("/");
  if(root){appendFileList(root,"/",json);root.close();}
  json+="]}";
  server.send(200,"application/json",json);
}

void handleDownload() {
  if(!sdReady || !server.hasArg("file")){server.send(400,"text/plain","Missing file or SD card");return;}
  String path=server.arg("file");
  if(!path.startsWith("/") || path.indexOf("..")>=0){server.send(400,"text/plain","Invalid path");return;}
  File f=SD.open(path,FILE_READ);
  if(!f || f.isDirectory()){if(f)f.close();server.send(404,"text/plain","File not found");return;}
  String filename=path.substring(path.lastIndexOf('/')+1);
  server.sendHeader("Content-Disposition","attachment; filename=\""+filename+"\"");
  server.streamFile(f,"application/octet-stream"); f.close();
}

void handleDelete() {
  if(!sdReady || !server.hasArg("file")){server.send(400,"text/plain","Missing file or SD card");return;}
  String path=server.arg("file");
  if(!path.startsWith("/") || path.indexOf("..")>=0 || path=="/"){server.send(400,"text/plain","Invalid path");return;}
  File f=SD.open(path,FILE_READ);
  if(!f || f.isDirectory()){if(f)f.close();server.send(404,"text/plain","File not found");return;}
  f.close();
  if(SD.remove(path))server.send(200,"text/plain","Deleted");
  else server.send(500,"text/plain","Delete failed");
}

void handleUploadBody() {
  HTTPUpload &u=server.upload();
  if(u.status==UPLOAD_FILE_START) {
    uploadError="";
    String name=safeBasename(u.filename);
    if(!name.length()){uploadError="Invalid filename";return;}
    String path="/"+name;
    if(SD.exists(path)) SD.remove(path);
    uploadFile=SD.open(path,FILE_WRITE);
    if(!uploadFile)uploadError="Could not create file";
  } else if(u.status==UPLOAD_FILE_WRITE) {
    if(uploadFile && uploadFile.write(u.buf,u.currentSize)!=u.currentSize)uploadError="SD write error";
  } else if(u.status==UPLOAD_FILE_END || u.status==UPLOAD_FILE_ABORTED) {
    if(uploadFile)uploadFile.close();
    if(u.status==UPLOAD_FILE_ABORTED)uploadError="Upload aborted";
  }
}

void handleUploadResponse() {
  if(!sdReady)server.send(503,"text/plain","SD card unavailable");
  else if(uploadError.length())server.send(500,"text/plain",uploadError);
  else server.send(200,"text/plain","Upload complete");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(OLED_SDA,OLED_SCL);
  oledReady=display.begin(SSD1306_SWITCHCAPVCC,OLED_ADDRESS);
  showOLED("DataNest","Starting...");

  SPI.begin(SD_SCK,SD_MISO,SD_MOSI,SD_CS);
  sdReady=SD.begin(SD_CS,SPI);
  Serial.println(sdReady?"MicroSD ready":"MicroSD initialization failed");

  WiFi.mode(WIFI_AP);
  bool apOK=WiFi.softAP(AP_SSID,AP_PASSWORD);
  if(!apOK) {
    Serial.println("Wi-Fi hotspot failed to start");
    showOLED("DataNest","Hotspot failed");
    return;
  }

  IPAddress ip=WiFi.softAPIP();
  Serial.print("Wi-Fi: ");Serial.println(AP_SSID);
  Serial.print("Password: ");Serial.println(AP_PASSWORD);
  Serial.print("Open browser: http://");Serial.println(ip);

  server.on("/",HTTP_GET,handleRoot);
  server.on("/api/files",HTTP_GET,handleFiles);
  server.on("/download",HTTP_GET,handleDownload);
  server.on("/delete",HTTP_POST,handleDelete);
  server.on("/upload",HTTP_POST,handleUploadResponse,handleUploadBody);
  server.onNotFound([](){server.send(404,"text/plain","Not found");});
  server.begin();

  showOLED("DataNest READY",String("WiFi: ")+AP_SSID,ip.toString());
  if(!sdReady)Serial.println("Insert/check MicroSD, then restart.");
}

void loop() {
  server.handleClient();
  delay(2);
}
