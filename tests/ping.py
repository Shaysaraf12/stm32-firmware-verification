import socket

HOST = "localhost"
PORT = 3456


# TODO 1: Connect to Renode
sock = socket.create_connection((HOST, PORT), timeout=5)

try:
    # TODO 2: Send PING command
    sock.sendall(b"PING\r\n")

    # TODO 3: Read until a full line arrives
    response = b""

    while b"\n" not in response:
        data = sock.recv(64)

        if not data:
            break

        response += data

    # TODO 4: Check the response
    answer = response.decode().strip()

    print("Response:", answer)

    if answer == "OK PONG":
        print("PASS")
    else:
        print("FAIL")

finally:
    sock.close()