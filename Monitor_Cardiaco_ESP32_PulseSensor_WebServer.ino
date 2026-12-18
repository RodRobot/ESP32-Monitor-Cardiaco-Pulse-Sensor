
/***************************************************************
 * PROJETO: MONITOR CARDÍACO COM ESP32 E PULSE SENSOR
 * AUTOR: RodRobot
 * PLACA: ESP32 DevKit
 * SENSOR: Pulse Sensor (Saída Analógica)
 * INTERFACE: Página Web com HTML, CSS e JavaScript
 * COMUNICAÇÃO: Wi-Fi Access Point (Rede própria do ESP32)
 *
 * FUNCIONAMENTO:
 * - Realiza a leitura do sinal analógico do Pulse Sensor.
 * - Identifica os pulsos e calcula a frequência cardíaca.
 * - Cria uma rede Wi-Fi própria no ESP32.
 * - Hospeda uma página web para acesso pelo celular.
 * - Exibe o BPM em números e anima um coração.
 *
 * REDE WI-FI:
 * Nome: RodRobot_Pulso
 * Senha: 12345678
 * Endereço: 192.168.4.1
 *
 ***************************************************************/

#include <WiFi.h>       // Biblioteca para comunicação Wi-Fi
#include <WebServer.h>  // Biblioteca para criar servidor HTTP

// =============================================================
// 1. CONFIGURAÇÃO DO SENSOR DE PULSO
// =============================================================

#define PINO_PULSO 34   // Pino ADC do ESP32 conectado ao sensor

const int LIMIAR_ALTO = 2100;   // Limite para detectar um pulso
const int LIMIAR_BAIXO = 1950;  // Limite para rearmar o detector

const unsigned long INTERVALO_MINIMO = 450;   // Intervalo mínimo entre pulsos (ms)
const unsigned long INTERVALO_MAXIMO = 1500;  // Intervalo máximo entre pulsos (ms)

bool pulsoDetectado = false;  // Indica se um pulso já foi detectado

unsigned long ultimoBatimento = 0;  // Armazena o instante do último pulso
unsigned long ultimaExibicao = 0;   // Controla a atualização do BPM

float intervalos[5];  // Armazena os últimos cinco intervalos entre pulsos

int indice = 0;       // Posição atual do vetor
int quantidade = 0;   // Quantidade de intervalos armazenados

int bpmAtual = 0;     // Valor atual da frequência cardíaca

// =============================================================
// 2. CONFIGURAÇÃO DA REDE WI-FI DO ESP32
// =============================================================

const char* ssid = "RodRobot_Pulso";  // Nome da rede Wi-Fi
const char* senha = "12345678";      // Senha da rede Wi-Fi

WebServer server(80);  // Cria servidor HTTP na porta 80

// =============================================================
// 3. PÁGINA WEB - HTML, CSS E JAVASCRIPT
// =============================================================

const char paginaHTML[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="pt-BR">

<head>

<meta charset="UTF-8">

<meta name="viewport"
content="width=device-width, initial-scale=1.0">

<title>RodRobot - Monitor Cardíaco</title>

<style>

/* Configuração geral da página */

* {
  box-sizing: border-box;
}

body {
  margin: 0;
  padding: 20px;
  background: #101827;
  color: white;
  font-family: Arial, sans-serif;
  text-align: center;
}

/* Cartão principal */

.container {
  max-width: 420px;
  margin: 20px auto;
  padding: 25px 15px;
  background: #1c293b;
  border-radius: 20px;
}

/* Título e subtítulo */

h2 {
  color: #ffffff;
  font-size: 23px;
}

.subtitulo {
  color: #aab8ca;
  font-size: 14px;
}

/* Área de animação do coração */

.coracao-area {
  height: 180px;
  display: flex;
  justify-content: center;
  align-items: center;
}

/* Controla a velocidade da animação */

.coracao-wrap {
  --duracao: 0.8s;
  animation: bater var(--duracao) infinite;
  animation-play-state: paused;
}

/* Forma principal do coração */

.coracao {
  width: 75px;
  height: 75px;
  background: #ff3155;
  position: relative;
  transform: rotate(-45deg);
  box-shadow: 0 0 25px #ff315577;
}

/* Partes superiores do coração */

.coracao::before,
.coracao::after {
  content: "";
  width: 75px;
  height: 75px;
  background: #ff3155;
  border-radius: 50%;
  position: absolute;
}

.coracao::before {
  top: -37px;
  left: 0;
}

.coracao::after {
  top: 0;
  left: 37px;
}

/* Animação do batimento cardíaco */

@keyframes bater {

  0%, 100% {
    transform: scale(1);
  }

  15% {
    transform: scale(1.22);
  }

  30% {
    transform: scale(1);
  }

  45% {
    transform: scale(1.15);
  }

  60% {
    transform: scale(1);
  }

}

/* Exibição numérica do BPM */

.bpm {
  font-size: 76px;
  font-weight: bold;
  color: #ffffff;
  margin: 5px 0;
}

/* Unidade de medida */

.unidade {
  color: #aab8ca;
  font-size: 20px;
}

/* Mensagem de funcionamento */

.status {
  margin-top: 25px;
  color: #35df9a;
  font-size: 14px;
}

/* Rodapé da página */

.rodape {
  margin-top: 30px;
  color: #8494a9;
  font-size: 12px;
}

</style>

</head>

<body>

<div class="container">

  <h2>RODROBOT</h2>

  <p class="subtitulo">
    MONITOR CARDÍACO COM ESP32
  </p>

  <!-- Área onde aparece o coração animado -->

  <div class="coracao-area">

    <div class="coracao-wrap" id="coracaoWrap">
      <div class="coracao"></div>
    </div>

  </div>

  <!-- Número de batimentos por minuto -->

  <div class="bpm" id="bpm">--</div>

  <div class="unidade">BPM</div>

  <!-- Estado da comunicação com o sensor -->

  <div class="status" id="status">
    Aguardando leitura do sensor...
  </div>

  <div class="rodape">
    Projeto didático RodRobot
  </div>

</div>

<script>

// Armazena o último BPM recebido

let ultimoBPM = -1;

// Função para receber os dados do ESP32

async function atualizarDados() {

  try {

    const resposta = await fetch('/bpm');  // Solicita os dados ao ESP32

    const dados = await resposta.json();   // Converte a resposta em JSON

    const bpm = dados.bpm;                 // Obtém o valor do BPM

    document.getElementById('bpm').innerText =
      bpm > 0 ? bpm : '--';                // Atualiza o número na página

    const coracao =
      document.getElementById('coracaoWrap');  // Localiza o coração

    const status =
      document.getElementById('status');      // Localiza o indicador de status

    if (bpm > 0) {

      status.innerText = 'Sensor recebendo sinal';

      coracao.style.animationPlayState = 'running';  // Inicia a animação

      if (bpm !== ultimoBPM) {

        const duracao = 60 / bpm;  // Calcula a duração do ciclo em segundos

        coracao.style.setProperty(
          '--duracao',
          duracao + 's'
        );

        ultimoBPM = bpm;  // Atualiza o último BPM recebido

      }

    } else {

      status.innerText = 'Aguardando batimentos...';

      coracao.style.animationPlayState = 'paused';  // Pausa o coração

      ultimoBPM = -1;

    }

  } catch (erro) {

    document.getElementById('status').innerText =
      'Reconectando...';  // Informa falha na comunicação

  }

}

// Atualiza os dados a cada 500 milissegundos

setInterval(atualizarDados, 500);

atualizarDados();  // Executa a primeira atualização

</script>

</body>
</html>

)rawliteral";

// =============================================================
// 4. FUNÇÃO PARA EXIBIR A PÁGINA PRINCIPAL
// =============================================================

void handleRoot() {

  server.send_P(
    200,          // Código HTTP de resposta bem-sucedida
    "text/html",  // Tipo de conteúdo enviado ao navegador
    paginaHTML    // Página HTML armazenada na memória Flash
  );

}

// =============================================================
// 5. FUNÇÃO PARA ENVIAR O BPM AO CELULAR
// =============================================================

void handleBPM() {

  unsigned long agora = millis();  // Obtém o tempo atual

  int bpm = bpmAtual;  // Copia o BPM calculado

  // Verifica se houve um pulso recente

  if (ultimoBatimento == 0 ||
      agora - ultimoBatimento > 2500) {

    bpm = 0;  // Zera a exibição se não houver pulso recente

  }

  // Monta a resposta no formato JSON

  String resposta = "{\"bpm\":";
  resposta += String(bpm);
  resposta += "}";

  server.send(
    200,                  // Código HTTP de resposta
    "application/json",   // Tipo de conteúdo enviado
    resposta              // Dados do BPM
  );

}

// =============================================================
// 6. CONFIGURAÇÃO INICIAL - SETUP
// =============================================================

void setup() {

  Serial.begin(115200);  // Inicializa o Monitor Serial

  analogReadResolution(12);  // Configura o ADC para 12 bits

  // Inicializa o ESP32 como ponto de acesso Wi-Fi

  WiFi.mode(WIFI_AP);

  WiFi.softAP(ssid, senha);  // Cria a rede Wi-Fi própria

  Serial.println();
  Serial.println("Rede Wi-Fi iniciada!");

  Serial.print("Nome da rede: ");
  Serial.println(ssid);

  Serial.print("IP do ESP32: ");
  Serial.println(WiFi.softAPIP());

  // Define os endereços disponíveis no servidor

  server.on("/", handleRoot);    // Página principal

  server.on("/bpm", handleBPM);  // Rota que fornece o BPM

  server.begin();  // Inicia o servidor web

  Serial.println("Servidor web iniciado!");

}

// =============================================================
// 7. LOOP PRINCIPAL
// =============================================================

void loop() {

  server.handleClient();  // Atende às solicitações do navegador

  int sinal = analogRead(PINO_PULSO);  // Lê o sinal analógico do sensor

  unsigned long agora = millis();  // Obtém o tempo atual

  // -----------------------------------------------------------
  // DETECÇÃO DO PULSO
  // -----------------------------------------------------------

  if (sinal > LIMIAR_ALTO && !pulsoDetectado) {

    pulsoDetectado = true;  // Registra a detecção do pulso

    if (ultimoBatimento != 0) {

      unsigned long intervalo =
        agora - ultimoBatimento;  // Calcula o intervalo entre pulsos

      // Aceita somente intervalos dentro da faixa definida

      if (intervalo >= INTERVALO_MINIMO &&
          intervalo <= INTERVALO_MAXIMO) {

        intervalos[indice] = intervalo;  // Armazena o intervalo

        indice = (indice + 1) % 5;  // Avança no vetor circular

        if (quantidade < 5) {

          quantidade++;  // Atualiza a quantidade de intervalos

        }

      }

    }

    ultimoBatimento = agora;  // Atualiza o instante do último pulso

  }

  // -----------------------------------------------------------
  // REARME DO DETECTOR
  // -----------------------------------------------------------

  if (sinal < LIMIAR_BAIXO) {

    pulsoDetectado = false;  // Permite detectar o próximo pulso

  }

  // -----------------------------------------------------------
  // CÁLCULO DA FREQUÊNCIA CARDÍACA
  // -----------------------------------------------------------

  if (agora - ultimaExibicao >= 1000) {

    ultimaExibicao = agora;  // Atualiza o controle de tempo

    if (quantidade > 0) {

      float soma = 0;  // Acumulador dos intervalos

      for (int i = 0; i < quantidade; i++) {

        soma += intervalos[i];  // Soma os intervalos armazenados

      }

      float media = soma / quantidade;  // Calcula a média dos intervalos

      bpmAtual = 60000.0 / media;  // Converte o intervalo em BPM

      Serial.print("BPM: ");
      Serial.println(bpmAtual);

    } else {

      bpmAtual = 0;  // Ainda não há intervalos válidos

      Serial.println("Aguardando batimentos...");

    }

  }

  delay(10);  // Pequeno intervalo entre as leituras do sensor

}
