from flask import Flask, render_template, jsonify
import serial
import threading
import time
from datetime import datetime

app = Flask(__name__)

# Konfigurasi Serial (Sesuaikan COM port Anda setelah Arduino dicolok)
ser = serial.Serial('COM3', 9600, timeout=1)
current_data = {"level": 0, "status": "Unknown", "time": ""}

def read_serial():
    global current_data
    while True:
        if ser.in_waiting > 0:
            try:
                line = ser.readline().decode('utf-8').strip()
                if line.isdigit():
                    level = int(line)
                    status = "PENUH" if level > 80 else "SEDANG" if level > 30 else "RENDAH"
                    current_data = {
                        "level": level,
                        "status": status,
                        "time": datetime.now().strftime("%H:%M:%S WIB")
                    }
            except:
                pass
        time.sleep(1)

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/data')
def get_data():
    return jsonify(current_data)

if __name__ == '__main__':
    # Jalankan pembacaan serial di thread terpisah
    threading.Thread(target=read_serial, daemon=True).start()
    app.run(debug=True, port=5000)