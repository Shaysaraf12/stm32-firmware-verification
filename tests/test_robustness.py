def test_long_command(board):
    response = board.send("X" * 200)
    assert response == "ERR UNKNOWN"

    response = board.send("PING")
    assert response == "OK PONG"


def test_many_pings(board):
    for i in range(200):
        response = board.send("PING")
        assert response == "OK PONG", f"failed at ping #{i}"


def test_garbage_then_ping(board):
    response = board.send("@@##$$%%")
    assert response == "ERR UNKNOWN"

    response = board.send("PING")
    assert response == "OK PONG"