#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "CESJT";
const char* password = "itisjtsmg";
const int rgb[3] = {0, 1, 2}; //Rojo, Verde, Azul
int color;

// Configuro sv asincrono
AsyncWebServer server(80);

// No cambia la página
const char pagina_template[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <title>Selector de Color RGB</title>
    <style>
        .titulo{
            text-align: center;
        }
        body{
            background-color: black;
            color: white;
        }
        .btn_color{
            display: flex;
            justify-content: center;
        }
        .btn_color a{
            display: inline-block;
            border-radius: 50%;
            width: 80px;
            height: 80px;
            border: 3px solid white;
        }
        .rojo  { background-color: red; }
        .verde { background-color: green; }
        .azul  { background-color: blue; }
        .blanco { background-color: white; }
        .gris  { background-color: #34495e; }
        
    </style>
</head>
    <body>
        <h1 class = "titulo">Selector de Color RGB</h1>
        <span>Color Actual: XXX</span>
        <div class="btn_color">
            <a href="/rojo" class="rojo"></a>
            <a href="/verde" class="verde"></a>
            <a href="/azul" class="azul"></a>
            <a href="/blanco" class="blanco"></a>
            <a href="/gris" class="gris"></a>
        </div>
    </body>
</html>
)rawliteral";


// Funciones dedicadas para cada ruta (/...)

// Función para manejar la petición a la página principal (/)
void handleRootRequest(AsyncWebServerRequest *request) {
    String pagina = pagina_template; //hago una variable para no modificar a la original
    //parte para cambiar lo que dice el boton una vez que se prende o apaga
    String textoBoton;
    switch(color){
      case 0:
        textoBoton = "Rojo";
      break;
      case 1:
        textoBoton = "Verde";
      break;
      case 2:
        textoBoton = "Azul";
      break;
      case 3:
        textoBoton = "Blanco";
      break;
      case 4:
        textoBoton = "Gris";
      break;
    }
    
    //pagina.replace busca el texto y lo reemplaza con lo que pongas. 
    pagina.replace("XXX", textoBoton);
    request->send(200, "text/html", pagina);
}
void Rojo(AsyncWebServerRequest *request){
    color = 0;
    digitalWrite(rgb[0], HIGH);
    digitalWrite(rgb[1], LOW);
    digitalWrite(rgb[2], LOW);
    request->redirect("/");
}

void Verde(AsyncWebServerRequest *request){
    color = 1;
    digitalWrite(rgb[1], HIGH);
    digitalWrite(rgb[0], LOW);
    digitalWrite(rgb[2], LOW);
    request->redirect("/");
}

void Azul(AsyncWebServerRequest *request){
    color = 2;
    digitalWrite(rgb[2], HIGH);
    digitalWrite(rgb[0], LOW);
    digitalWrite(rgb[1], LOW);
    request->redirect("/");
}

void Blanco(AsyncWebServerRequest *request){
    color = 3;
    for(int i = 0; i < 3; i++){
      digitalWrite(rgb[i], HIGH);
    }
    request->redirect("/");
}

void Gris(AsyncWebServerRequest *request){
    color = 4;
    for(int i = 0; i < 3; i++){
      digitalWrite(rgb[i], LOW);
    }
    request->redirect("/");
}
void setup() {
  for(int i = 0; i < 3; i++){
    pinMode(rgb[i], OUTPUT);
  }
  Serial.begin(115200);
  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  // Conexion wifi como antes
  int timeout = 20; 
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(500);
    Serial.print(".");
    timeout--;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFallo la conexion. Reiniciando...");
    delay(1000);
    ESP.restart();
  }
  Serial.println("\nWiFi conectado!");
  Serial.print("Dirección IP: http://");
  Serial.println(WiFi.localIP());

  // defino las rutas para las request 
  // Ahora ponemos el nombre de nuestra función dedicada
  server.on("/", HTTP_GET, handleRootRequest);
  server.on("/rojo", HTTP_GET, Rojo);
  server.on("/verde", HTTP_GET, Verde);
  server.on("/azul", HTTP_GET, Azul);
  server.on("/blanco", HTTP_GET, Blanco);
  server.on("/gris", HTTP_GET, Gris);

  // Iniciar servidor
  server.begin();
}

void loop() {
  // El loop sigue libre para las tareas de hardware

}