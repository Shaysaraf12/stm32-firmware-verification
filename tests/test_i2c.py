def test_i2c_id(board):
    assert board.send("I2C_ID") == "OK 0x55"

def test_read_missing_device(board):
    response = board.send("I2C_READ 50 00")
    assert response == "ERR I2C"


def test_sensor_still_works_after_error(board):
    response = board.send("I2C_READ 50 00")
    assert response == "ERR I2C"

    response = board.send("I2C_READ 77 D0")
    assert response == "OK 0x55"

