import serial
import json
import requests
import time
from datetime import datetime

# ==========================
# CONFIGURAÇÕES
# ==========================

PORTA_SERIAL = "COM3"
BAUDRATE = 9600

URL_SCRIPT = "https://script.google.com/macros/s/AKfycby1AXxWSWxLyfxB_ZxJwKqUVlZHsYIBz7jwGaZBmZyKU_-lLGfFFk-oFeSgyw0AbzgWhA/exec"

# 5 minutos
INTERVALO_GRAVACAO = 300

# Sensibilidade mínima para considerar mudança
DELTA_TEMP = 1.0      # 1°C
DELTA_SOLO = 5        # 5%
DELTA_LUZ = 50        # 50 pontos do LDR


# ==========================
# CONTROLE
# ==========================

ultimo_tempo = 0

ultimo_estado = {
    "temperatura": None,
    "umidadeSolo": None,
    "luminosidade": None,
    "bomba": None,
    "ventilador": None,
    "alerta1": None,
    "alerta2": None,
    "alerta3": None
}


# ==========================
# CONEXÃO SERIAL
# ==========================

try:
    arduino = serial.Serial(PORTA_SERIAL, BAUDRATE, timeout=2)
    time.sleep(2)
    print("Monitor iniciado...")

except serial.SerialException as erro:
    print("Erro ao abrir porta serial:", erro)
    exit()


# ==========================
# FUNÇÃO PARA VERIFICAR MUDANÇAS
# ==========================

def houve_mudanca(temp, solo, luz, bomba, ventilador, a1, a2, a3):

    # Primeira execução
    if ultimo_estado["temperatura"] is None:
        return True

    # Temperatura
    if abs(temp - ultimo_estado["temperatura"]) >= DELTA_TEMP:
        return True

    # Solo
    if abs(solo - ultimo_estado["umidadeSolo"]) >= DELTA_SOLO:
        return True

    # Luz
    if abs(luz - ultimo_estado["luminosidade"]) >= DELTA_LUZ:
        return True

    # Atuadores
    if bomba != ultimo_estado["bomba"]:
        return True

    if ventilador != ultimo_estado["ventilador"]:
        return True

    # Alertas
    if a1 != ultimo_estado["alerta1"]:
        return True

    if a2 != ultimo_estado["alerta2"]:
        return True

    if a3 != ultimo_estado["alerta3"]:
        return True

    return False


# ==========================
# LOOP PRINCIPAL
# ==========================

while True:

    try:

        linha = arduino.readline().decode("utf-8", errors="ignore").strip()

        if linha == "" or not linha.startswith("{"):
            continue

        print(f"Recebido: {linha}")

        dados = json.loads(linha)


        # ==========================
        # DADOS
        # ==========================

        temperatura = float(dados.get("temperatura", 0))
        solo = int(dados.get("umidadeSolo", 0))
        luz = int(dados.get("luminosidade", 0))

        bomba = dados.get("bomba", "OFF")
        ventilador = dados.get("ventilador", "OFF")

        alerta = dados.get("alerta", "")


        # ==========================
        # ALERTAS
        # ==========================

        lista = alerta.split("|") if alerta else []
        lista = [x.strip() for x in lista if x.strip()]

        alerta1 = lista[0] if len(lista) > 0 else "NORMAL"
        alerta2 = lista[1] if len(lista) > 1 else "NORMAL"
        alerta3 = lista[2] if len(lista) > 2 else "NORMAL"


        # ==========================
        # VERIFICA MUDANÇAS
        # ==========================

        mudou = houve_mudanca(
            temperatura, solo, luz,
            bomba, ventilador,
            alerta1, alerta2, alerta3
        )

        passou_tempo = (time.time() - ultimo_tempo) >= INTERVALO_GRAVACAO


        # ==========================
        # ENVIA SOMENTE SE NECESSÁRIO
        # ==========================

        if mudou or passou_tempo:

            agora = datetime.now()

            payload = {
                "data": agora.strftime("%d/%m/%Y"),
                "hora": agora.strftime("%H:%M:%S"),

                "temperatura": temperatura,
                "umidadeSolo": solo,
                "luminosidade": luz,

                "bomba": bomba,
                "ventilador": ventilador,

                "alerta1": alerta1,
                "alerta2": alerta2,
                "alerta3": alerta3
            }

            print("Enviando para planilha...")

            resposta = requests.post(
                URL_SCRIPT,
                json=payload,
                timeout=10
            )

            print("STATUS:", resposta.status_code)
            print("RESPOSTA:", resposta.text)
            print("-" * 50)

            # Atualiza último estado
            ultimo_estado["temperatura"] = temperatura
            ultimo_estado["umidadeSolo"] = solo
            ultimo_estado["luminosidade"] = luz
            ultimo_estado["bomba"] = bomba
            ultimo_estado["ventilador"] = ventilador
            ultimo_estado["alerta1"] = alerta1
            ultimo_estado["alerta2"] = alerta2
            ultimo_estado["alerta3"] = alerta3

            ultimo_tempo = time.time()


    except json.JSONDecodeError:
        print("JSON inválido recebido.")

    except Exception as erro:
        print("Erro:", erro)
        time.sleep(2)