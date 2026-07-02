const { SerialPort } = require("serialport");

SerialPort.list().then((portas) => {
  console.log("Portas seriais encontradas:");
  portas.forEach((porta) => {
    console.log(`${porta.path} - ${porta.manufacturer || "sem fabricante"}`);
  });
}).catch((erro) => {
  console.error("Erro ao listar portas:", erro.message);
});
