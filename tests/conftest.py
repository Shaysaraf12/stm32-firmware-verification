import os
import signal
import socket
import subprocess
import time
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent   # the fw-verif folder
HOST = "localhost"
PORT = 3456


class Board:
    def __init__(self, sock):
        self.sock = sock

    def send(self, command):
        """Send one command line and return the answer line (as str, stripped)."""

        # שליחת הפקודה
        self.sock.sendall(command.encode() + b"\r\n")

        # קריאת התשובה עד שמגיע תו ירידת שורה
        data = b""

        while b"\n" not in data:
            chunk = self.sock.recv(64)

            if not chunk:
                raise ConnectionError("Connection closed")

            data += chunk

        return data.decode().strip()


def connect_with_retry(timeout_s=30):
    """Renode needs a few seconds to start: keep trying to connect."""

    start_time = time.time()

    while time.time() - start_time < timeout_s:
        try:
            sock = socket.create_connection((HOST, PORT), timeout=5)
            return sock

        except OSError:
            time.sleep(0.5)

    raise TimeoutError("Renode did not open the port")


@pytest.fixture(scope="session")
def board():
    # Start Renode in the background, without windows
    proc = subprocess.Popen(
        ["renode", "--disable-xwt", "--console", "-e", "include @renode/board.resc; start"],
        cwd=ROOT,
        stdin=subprocess.PIPE,           # keeps Renode from exiting
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        start_new_session=True,          # so we can stop Renode and all its children
    )
    try:
        sock = connect_with_retry()
        yield Board(sock)                # tests run here
        sock.close()
    finally:
        os.killpg(proc.pid, signal.SIGTERM)   # stop Renode
        proc.wait(timeout=10)