const express = require("express");
const cors = require("cors");
const path = require("path");
const { SerialPort } = require("serialport");
const { ReadlineParser } = require("@serialport/parser-readline");

const app = express();
const HTTP_PORT = process.env.PORT || 3000;
const SERIAL_PORT = process.env.SERIAL_PORT || "COM4";
const BAUD_RATE = 115200;

let ultimoDado = {
  co: 42.0,
  temperatura: 28.0,
  umidade: 62.0,
  luminosidade: 8000,
  ldrRaw: 0,
  alerta: false,
  status: "NORMAL",
  timestamp: 0
};

app.use(cors());
app.use(express.static(__dirname));

app.get("/dados", (req, res) => {
  res.setHeader("Cache-Control", "no-store");
  res.json(ultimoDado);
});

app.get("/health", (req, res) => {
  res.json({ ok: true, serialPort: SERIAL_PORT, lastTimestamp: ultimoDado.timestamp });
});

app.get("/", (req, res) => {
  res.sendFile(path.join(__dirname, "index.html"));
});

function iniciarSerial() {
  const porta = new SerialPort({
    path: SERIAL_PORT,
    baudRate: BAUD_RATE
  });

  const parser = porta.pipe(new ReadlineParser({ delimiter: "\n" }));

  porta.on("open", () => {
    console.log("ESP32 conectado na porta:", SERIAL_PORT);
  });

  porta.on("error", (erro) => {
    console.log("Erro na porta serial:", erro.message);
  });

  parser.on("data", (linha) => {
    try {
      const texto = linha.trim();

      if (!texto.startsWith("{")) {
        return;
      }

      const dados = JSON.parse(texto);
      ultimoDado = dados;

      console.log("Dados recebidos:", ultimoDado);
    } catch (erro) {
      console.log("Linha ignorada:", linha);
    }
  });
}

app.listen(HTTP_PORT, () => {
  console.log("Servidor de telemetria iniciado:");
  console.log(`http://localhost:${HTTP_PORT}`);
  console.log(`Rota dos dados: http://localhost:${HTTP_PORT}/dados`);
  console.log("Porta serial configurada:", SERIAL_PORT);
});

iniciarSerial();
