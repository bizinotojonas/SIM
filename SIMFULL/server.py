from flask import Flask, render_template, jsonify
import paho.mqtt.client as mqtt

MQTT_BROKER = "10.204.35.87"
MQTT_PORT = 1883

soil_humidity = "--"

app = Flask(__name__)

# ---------------- MQTT ----------------

def on_connect(client, userdata, flags, reason_code, properties):
    print("MQTT conectado")

    client.subscribe("soil/umidity")

def on_message(client, userdata, msg):
    global soil_humidity

    if msg.topic == "soil/umidity":
        soil_humidity = msg.payload.decode()
        print("Umidade recebida:", soil_humidity)

mqtt_client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)

mqtt_client.on_connect = on_connect
mqtt_client.on_message = on_message

print("Conectando ao broker MQTT...")

mqtt_client.connect(MQTT_BROKER, MQTT_PORT, 60)

mqtt_client.loop_start()

# ---------------- WEB ----------------

@app.route("/")
def index():
    return render_template("index.html")

@app.route("/humidity")
def humidity():
    return jsonify({"humidity": soil_humidity})

@app.route("/water")
def water():
    mqtt_client.publish("pump/control", "1")
    print("Comando de irrigação enviado")
    return {"status": "ok"}

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)