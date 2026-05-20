let puerto;
let writer;
let reader;

let conectado = false;

async function conectarESP32() {

  if (conectado) {

    conectado = false;

    try {

      await reader.cancel();

      reader.releaseLock();

      writer.releaseLock();

      await puerto.close();
    }
    catch (error) {

      console.log(error);
    }

    document.getElementById("estadoConexion").innerText =
      "Desconectado";

    document.getElementById("btnConexion").innerText =
      "Conectar";

    return;
  }

  try {

    puerto =
      await navigator.serial.requestPort();

    await puerto.open({
      baudRate: 115200
    });

    writer =
      puerto.writable.getWriter();

    reader =
      puerto.readable.getReader();

    conectado = true;

    document.getElementById("estadoConexion").innerText =
      "ESP32 conectado";

    document.getElementById("btnConexion").innerText =
      "Desconectar";

    leerDatos();
  }
  catch (error) {

    console.log(error);

    alert("Error al conectar ESP32");
  }
}

async function leerDatos() {

  const decoder =
    new TextDecoder();

  let buffer = "";

  while (conectado) {

    try {

      const { value, done } =
        await reader.read();

      if (done) {

        break;
      }

      buffer +=
        decoder.decode(value);

      let lineas =
        buffer.split("\n");


      buffer =
        lineas.pop();

      lineas.forEach(linea => {

        linea =
          linea.trim();

        console.log(linea);

        try {

          const datos =
            JSON.parse(linea);

          if (
            datos.t !== undefined &&
            datos.h !== undefined
          ) {

            agregarRegistro(
              datos.t,
              datos.h
            );
          }
        }
        catch {
        }
      });
    }
    catch (error) {

      console.log(error);
    }
  }
}

function agregarRegistro(temp, hum) {

  const tabla =
    document.getElementById("tablaSensores");

  const fila =
    document.createElement("tr");

  const hora =
    new Date().toLocaleTimeString();

  fila.innerHTML = ` <td>${hora}</td>
    <td>${temp} °C</td>
    <td>${hum} %</td>`;

  tabla.prepend(fila);
}

async function enviarComando(comando) {

  if (!conectado) {

    alert("Conecta el ESP32");

    return;
  }

  try {

    const encoder =
      new TextEncoder();

    await writer.write(
      encoder.encode(comando + "\n")
    );

    document.getElementById("estadoLed").innerText =
      comando;
  }
  catch (error) {

    console.log(error);
  }
}