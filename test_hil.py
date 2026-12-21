import json
import subprocess
from pathlib import Path

BIN = Path(__file__).parent / "firmware" / "target.elf"

def send_cmd(cmd: str) -> str:
    proc = subprocess.run(
        [str(BIN)],
        input=f"{cmd}\n",
        capture_output=True,
        text=True,
        timeout=3,
    )
    return proc.stdout

def test_boot_and_ping():
    out = send_cmd("PING")
    assert "BOOT: HIL Target Ready" in out
    assert "PONG" in out

def test_read_sensor_json():
    out = send_cmd("READ_SENSOR")
    json_line = [line for line in out.splitlines() if line.startswith("{")][0]
    data = json.loads(json_line)
    assert "temp_c" in data and "voltage_v" in data

def test_crash_protection():
    proc = subprocess.run(
        [str(BIN)],
        input="CRASH\n",
        capture_output=True,
        text=True,
        timeout=3,
    )
    assert proc.returncode == 0, f"Firmware crashed with code {proc.returncode}!"
    assert "Fault protection active" in proc.stdout
