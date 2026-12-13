def test_ping(board):
    assert board.send("PING") == "OK PONG"


def test_unknown_command(board):
    assert board.send("HELLO") == "ERR UNKNOWN"