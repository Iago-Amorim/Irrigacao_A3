#include <WiFi.h>
#include <ESPAsyncWebSrv.h>

// ====== CONFIGURAÇÃO DO Wi-Fi ======
const char* ssid = "projeto_irrigacao";
const char* password = "12345A3";

// ====== PINOS ======
#define SENSOR_PIN 33  // Sensor de umidade EF-48
#define IN1 16         // Ponte H entrada 1
#define IN2 17         // Ponte H entrada 2

// ====== SERVIDOR ======
AsyncWebServer server(80);

// ====== VARIÁVEIS ======
bool bombaManual = false;   // Se o botão foi acionado manualmente
bool bombaAtiva = false;    // Estado real da bomba
int umidadePercent = 0;     // Percentual de umidade

// ====== FUNÇÕES ======
void ligaBomba(const char* motivo = "") {
  if (!bombaAtiva) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    bombaAtiva = true;
    Serial.print("🚿 Bomba LIGADA ");
    if (motivo && strlen(motivo) > 0) Serial.print(motivo);
    Serial.println();
  }
}

void desligaBomba(const char* motivo = "") {
  if (bombaAtiva) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    bombaAtiva = false;
    Serial.print("💧 Bomba DESLIGADA ");
    if (motivo && strlen(motivo) > 0) Serial.print(motivo);
    Serial.println();
  }
}

int lerUmidade() {
  int valorADC = analogRead(SENSOR_PIN);
  int seco = 3500;
  int molhado = 1200;
  int percentual = map(valorADC, seco, molhado, 0, 100);
  percentual = constrain(percentual, 0, 100);

  Serial.print("🌡️ Sensor: ");
  Serial.print(valorADC);
  Serial.print(" → ");
  Serial.print(percentual);
  Serial.println("%");

  return percentual;
}

// ====== PÁGINA HTML ======
const char* paginaHTML = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-br">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>💧 Projeto de Irrigação</title>
<style>
  body {
    font-family: "Segoe UI", Arial, sans-serif;
    background: linear-gradient(180deg, #e8f5e9, #f1f8e9);
    margin: 0;
    padding: 0;
    color: #333;
  }
  header {
    background: #2e7d32;
    color: white;
    padding: 1rem;
    font-size: 1.5rem;
    text-align: center;
  }
  main {
    padding: 20px;
    max-width: 400px;
    margin: auto;
    text-align: center;
  }
  .status {
    font-size: 1.2rem;
    margin-top: 15px;
  }
  .bar-container {
    width: 100%;
    height: 25px;
    background: #c8e6c9;
    border-radius: 15px;
    margin: 15px 0;
    overflow: hidden;
  }
  .bar {
    height: 25px;
    background: #4CAF50;
    width: 0%;
    transition: width 0.6s ease;
  }
  button {
    width: 100%;
    background: #43a047;
    color: white;
    border: none;
    padding: 15px;
    font-size: 1.1rem;
    border-radius: 10px;
    cursor: pointer;
    transition: background 0.3s;
  }
  button.off {
    background: #e53935;
  }
  button:active {
    transform: scale(0.97);
  }
  footer {
    font-size: 0.8rem;
    color: #666;
    margin: 20px 0;
    text-align: center;
  }
  @media (max-width: 500px) {
    header { font-size: 1.2rem; padding: 0.8rem; }
    button { font-size: 1rem; padding: 12px; }
  }
</style>
</head>
<body>
  <header>💧 Projeto de Irrigação</header>
  <main>
    <p class="status">Umidade do Solo: <strong><span id="umidade">0</span>%</strong></p>
    <div class="bar-container">
      <div class="bar" id="barra"></div>
    </div>
    <button id="botao" onclick="toggleBomba()">Ativar Bomba Manual</button>
  </main>
  <footer>ESP32 © 2025</footer>

<script>
async function atualizar() {
  try {
    const r = await fetch("/dados");
    const d = await r.json();
    document.getElementById("umidade").innerText = d.umidade;
    document.getElementById("barra").style.width = d.umidade + "%";
    const botao = document.getElementById("botao");
    botao.className = d.manual ? "off" : "";
    botao.innerText = d.manual ? "Desligar Bomba" : "Ativar Bomba Manual";
  } catch (e) {
    console.error("Erro ao atualizar:", e);
  }
}
async function toggleBomba() {
  await fetch("/toggle");
  atualizar();
}
setInterval(atualizar, 2000);
atualizar();
</script>
</body>
</html>
)rawliteral";

// ====== SETUP ======
void setup() {
  Serial.begin(115200);
  Serial.println("\n🚀 Iniciando sistema de irrigação...");

  pinMode(SENSOR_PIN, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  desligaBomba("(inicialização)");

  // Inicia Wi-Fi como Access Point
  WiFi.mode(WIFI_AP);
  bool apOk = WiFi.softAP(ssid, password);

  delay(1000);
  Serial.println("✅ WiFi AP iniciado");
  Serial.print("📶 SSID: "); Serial.println(ssid);
  Serial.print("🌐 IP local: "); Serial.println(WiFi.softAPIP());

  // ====== ROTAS ======
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    Serial.println("🌍 Página HTML acessada");
    request->send(200, "text/html", paginaHTML);
  });

  server.on("/dados", HTTP_GET, [](AsyncWebServerRequest *request){
    umidadePercent = lerUmidade();
    String json = "{\"umidade\":" + String(umidadePercent) +
                  ",\"manual\":" + String(bombaManual ? "true" : "false") + "}";
    request->send(200, "application/json", json);
  });

  server.on("/toggle", HTTP_GET, [](AsyncWebServerRequest *request){
    bombaManual = !bombaManual;
    Serial.print("🧠 Botão HTML acionado → ");
    Serial.println(bombaManual ? "LIGAR BOMBA MANUAL" : "DESLIGAR BOMBA MANUAL");
    if (bombaManual) ligaBomba("(manual)"); else desligaBomba("(manual)");
    request->send(200, "text/plain", "OK");
  });

  server.begin();
  Serial.println("🌐 Servidor HTTP iniciado com sucesso!");
}

// ====== LOOP PRINCIPAL ======
void loop() {
  umidadePercent = lerUmidade();

  // Lógica automática (somente se bomba manual não estiver ligada)
  if (!bombaManual) {
    if (umidadePercent < 40) {
      ligaBomba("(automático - solo seco)");
    } else if (umidadePercent > 70) {
      desligaBomba("(automático - solo úmido)");
    }
  }

  delay(2000);
}
