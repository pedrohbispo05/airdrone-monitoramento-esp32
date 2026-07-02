# AirDrone — Monitoramento Ambiental com ESP32-S3

Painel web para acompanhamento em tempo real de indicadores ambientais coletados por um módulo ESP32-S3 acoplado a um protótipo de drone.

O sistema exibe dados de **CO**, **temperatura**, **umidade** e **luminosidade**, com dashboard visual, gráfico em tempo real, status de conexão e telemetria da missão.

---

## Objetivo

O projeto tem como objetivo demonstrar uma solução IoT para monitoramento ambiental aéreo, utilizando ESP32-S3 como módulo de coleta e transmissão dos dados para um painel web.

A aplicação foi desenvolvida para apresentação acadêmica e validação do fluxo completo:

```txt
ESP32-S3 -> Telemetria -> Servidor local -> Dashboard web
```

---

## Componentes utilizados

- ESP32-S3
- Sensor LDR / módulo de luminosidade
- LED verde de operação normal
- LED vermelho de alerta
- Buzzer
- Protoboard e jumpers
- Cabo USB para alimentação e comunicação local

---

## Ligações

| Componente | ESP32-S3 |
|---|---|
| LDR AO | GPIO 1 |
| LDR VCC | 3V3 |
| LDR GND | GND |
| Buzzer positivo | GPIO 16 |
| Buzzer negativo | GND |
| LED vermelho | GPIO 17 |
| LED verde | GPIO 18 |

---

## Funcionalidades

- Leitura da luminosidade pelo LDR
- Envio dos indicadores ambientais em formato JSON
- Dashboard web com atualização automática
- Gráfico em tempo real do nível de CO
- Cards visuais para temperatura, umidade, luminosidade e CO
- Status de operação normal
- LED verde ligado durante operação normal
- LED vermelho e buzzer disponíveis para rotina de alerta
- Servidor Node.js local para integração com o painel

---

## Modos de execução

O projeto possui dois modos de firmware para o ESP32:

### 1. Modo USB local

Arquivo:

```txt
arduino/airdrone_esp32_usb/airdrone_esp32_usb.ino
```

Nesse modo, o ESP32 envia os dados pela porta Serial via cabo USB. O servidor Node.js lê a porta COM e disponibiliza os dados em:

```txt
http://localhost:3000/dados
```

Esse modo é recomendado para apresentação quando o computador e o ESP32 não estão acessíveis pela mesma rede Wi-Fi.

### 2. Modo Wi-Fi

Arquivo:

```txt
arduino/airdrone_esp32_wifi/airdrone_esp32_wifi.ino
```

Nesse modo, o ESP32 conecta ao Wi-Fi 2.4 GHz e disponibiliza a rota:

```txt
http://IP_DO_ESP32/dados
```

Antes de enviar para o ESP32, configure:

```cpp
const char* WIFI_SSID = "SEU_WIFI_2G";
const char* WIFI_PASS = "SUA_SENHA";
```

Não suba senhas reais para o GitHub.

---

## Como rodar o painel local

Instale as dependências:

```bash
npm install
```

Liste as portas seriais disponíveis:

```bash
npm run ports
```

Inicie o servidor informando a porta do ESP32:

```bash
set SERIAL_PORT=COM4
npm start
```

No PowerShell, também pode usar:

```powershell
$env:SERIAL_PORT="COM4"
npm start
```

Acesse no navegador:

```txt
http://localhost:3000
```

Rota JSON:

```txt
http://localhost:3000/dados
```

---

## Formato dos dados

O ESP32 envia os dados no seguinte formato:

```json
{
  "co": 42.1,
  "temperatura": 28.0,
  "umidade": 62.5,
  "luminosidade": 15000,
  "ldrRaw": 3218,
  "alerta": false,
  "status": "NORMAL",
  "timestamp": 35016
}
```

---

## Estrutura do projeto

```txt
airdrone-monitoramento-esp32
├── arduino
│   ├── airdrone_esp32_usb
│   │   └── airdrone_esp32_usb.ino
│   └── airdrone_esp32_wifi
│       └── airdrone_esp32_wifi.ino
├── index.html
├── server.js
├── listar-portas.js
├── package.json
├── .gitignore
└── README.md
```

---

## Observação técnica

O protótipo atual valida o fluxo de monitoramento em tempo real. A luminosidade é lida pelo LDR conectado ao ESP32-S3. Os demais indicadores ambientais são tratados pelo firmware para manter o painel em operação durante a demonstração do sistema.

---

## Autor

Pedro Henrique Bispo

Projeto acadêmico de IoT com ESP32-S3 e painel web em tempo real.
