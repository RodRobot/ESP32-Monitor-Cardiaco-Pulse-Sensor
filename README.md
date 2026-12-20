# ❤️ Monitor Cardíaco com ESP32 e Pulse Sensor

**Projeto RodRobot – Eletrônica, Programação e Robótica na Prática!**

Projeto didático de monitoramento de batimentos cardíacos utilizando o **ESP32** e o sensor óptico **Pulse Sensor CJMCU**.

O sistema realiza a leitura do sinal analógico do sensor, calcula a frequência cardíaca em BPM e disponibiliza os resultados em uma página web hospedada diretamente no ESP32.

O usuário pode acessar a interface pelo celular utilizando a rede Wi-Fi criada pela própria placa, sem necessidade de roteador ou conexão com a internet.

---

## 📌 Apresentação do projeto

O Pulse Sensor utiliza o princípio da fotopletismografia (PPG) para identificar variações na luz refletida pela pele.

Quando o coração bombeia sangue, o volume sanguíneo nos pequenos vasos do dedo varia. Essas alterações modificam a intensidade da luz recebida pelo fotossensor.

O circuito transforma essas variações em um sinal elétrico analógico, que é enviado ao ESP32 para processamento.

O programa identifica os pulsos, calcula os intervalos entre eles e utiliza a média dos últimos cinco intervalos válidos para estimar a frequência cardíaca.

Os resultados são apresentados em uma página web com:

- Valor dos batimentos por minuto (BPM).
- Coração animado conforme a frequência detectada.
- Atualização automática dos dados.
- Interface adaptada para celular.
- Rede Wi-Fi própria do ESP32.

## 🧰 Componentes utilizados

| Quantidade | Componente |
|---|---|
| 1 | ESP32 DevKit |
| 1 | Pulse Sensor CJMCU |
| 1 | Protoboard |
| 3 | Fios jumper |
| 1 | Cabo USB |
| 1 | Tira de velcro para fixação do sensor |

## 🔌 Ligações do Pulse Sensor ao ESP32

O sensor utiliza três conexões:

| Pulse Sensor | ESP32 | Cor do fio |
|---|---|---|
| VCC | 3,3 V | Vermelho |
| GND | GND | Preto |
| OUT | GPIO 34 | Amarelo |

**Atenção:** neste projeto, o sensor é alimentado com 3,3 V. Verifique a compatibilidade elétrica do módulo utilizado antes de realizar a conexão.

### 📷 Montagem

A montagem utiliza uma protoboard para facilitar as conexões entre o ESP32 e o Pulse Sensor.

O sensor é posicionado na ponta do dedo e fixado com uma pequena tira de velcro, mantendo o contato durante a leitura.

## ⚙️ Funcionamento do programa

O código foi desenvolvido utilizando a Arduino IDE e está organizado em algumas etapas principais.

### 1. Leitura analógica

O ESP32 recebe o sinal do Pulse Sensor pelo GPIO 34.

```cpp
#define PINO_PULSO 34

int sinal = analogRead(PINO_PULSO);
```

O GPIO 34 funciona como entrada analógica no ESP32 clássico.

### 2. Detecção dos pulsos

O programa utiliza dois limites para identificar a variação do sinal:

```cpp
const int LIMIAR_ALTO = 2100;
const int LIMIAR_BAIXO = 1950;
```

Essa diferença cria uma histerese, ajudando a evitar múltiplas detecções durante a mesma passagem pelo limiar.

### 3. Armazenamento dos intervalos

O programa utiliza um vetor para armazenar os cinco últimos intervalos válidos entre os pulsos:

```cpp
float intervalos[5];
```

Também são utilizados limites de tempo para descartar intervalos muito curtos ou muito longos:

```cpp
const unsigned long INTERVALO_MINIMO = 450;
const unsigned long INTERVALO_MAXIMO = 1500;
```

### 4. Cálculo da frequência cardíaca

O programa soma os intervalos armazenados, calcula a média e converte o resultado em batimentos por minuto.

```cpp
float media = soma / quantidade;

bpmAtual = 60000.0 / media;
```

O número 60000 representa a quantidade de milissegundos em um minuto.

**Exemplo:**

- Intervalo médio: 800 ms
- Cálculo: 60000 / 800
- Resultado: 75 BPM

### 5. Criação da rede Wi-Fi

O ESP32 trabalha no modo Access Point (AP), criando sua própria rede Wi-Fi.

```cpp
const char* ssid = "RodRobot_Pulso";
const char* senha = "12345678";

WiFi.mode(WIFI_AP);
WiFi.softAP(ssid, senha);
```

O celular pode se conectar diretamente à rede criada pela placa.

### 6. Servidor web

O projeto utiliza a biblioteca WebServer para disponibilizar a página HTML.

```cpp
WebServer server(80);
```

A página principal é apresentada pelo endereço `/`, enquanto a rota `/bpm` fornece os dados em formato JSON.

O JavaScript consulta essa rota periodicamente e atualiza o valor dos batimentos e a animação do coração.

## 📱 Como utilizar o projeto

1. Abra o código na Arduino IDE.
2. Selecione a placa ESP32 Dev Module ou a placa compatível com seu hardware.
3. Configure a porta COM correspondente.
4. Faça o upload do programa.
5. Abra o Monitor Serial com velocidade de 115200 baud.
6. Verifique se a rede Wi-Fi foi iniciada.
7. No celular, conecte-se à rede **RodRobot_Pulso**.
8. Utilize a senha **12345678**.
9. Abra o navegador e acesse o endereço **192.168.4.1**.
10. Posicione o sensor na ponta do dedo, fixe com velcro sem apertar excessivamente e aguarde a estabilização da leitura.

**Importante:** o endereço 192.168.4.1 é o endereço padrão do Access Point do ESP32 nesta configuração.

## 💻 Bibliotecas utilizadas

O projeto utiliza bibliotecas disponíveis no ambiente Arduino-ESP32:

- `WiFi.h` – gerenciamento da rede Wi-Fi.
- `WebServer.h` – criação do servidor HTTP.

Não é necessário instalar bibliotecas externas para essas funcionalidades.

## 🖥️ Tecnologias utilizadas

- ESP32
- Arduino IDE
- Linguagem C++
- HTML
- CSS
- JavaScript
- Wi-Fi Access Point
- Servidor Web HTTP
- Conversor analógico-digital (ADC)
- Fotopletismografia (PPG)

## 🔗 Links do projeto

**📖 Artigo completo no blog RodRobot:**

https://rodrobot.blogspot.com/2026/12/monitor-cardiaco-com-esp32-e-pulse.html

**🎬 Vídeo demonstrativo no YouTube:**

[LINK DO VÍDEO NO YOUTUBE – ADICIONAR POSTERIORMENTE]

**🌐 Página de projetos RodRobot:**

https://rodrobot.blogspot.com/p/projetos.html

## ⚠️ Aviso importante

Este projeto possui finalidade exclusivamente didática e experimental.

O sistema demonstra conceitos de eletrônica, sensores ópticos, processamento de sinais e programação com ESP32.

Não é um equipamento médico, não possui validação clínica e não deve ser utilizado para diagnóstico, tratamento ou monitoramento profissional da saúde.

Os valores apresentados podem sofrer interferências relacionadas ao posicionamento do dedo, movimento, pressão sobre o sensor e iluminação ambiente.

## 👨‍💻 Desenvolvido por

**RODROBOT – Eletrônica, Programação e Robótica na Prática!**

Compartilhando projetos, experiências e conhecimentos sobre ESP32, Arduino, sensores, microcontroladores, IoT e robótica.

⭐ Se este projeto foi útil para você, deixe uma estrela no repositório!
