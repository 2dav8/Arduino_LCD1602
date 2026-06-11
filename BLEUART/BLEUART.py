import asyncio
from bleak import BleakClient, BleakScanner

DEVICE_NAME = "DooZ_01"
UART_TX_UUID = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"


async def connect_device():
    while True:
        print("Scanning...")

        devices = await BleakScanner.discover()
        target = None

        for d in devices:
            print(f"{d.name} ({d.address})")

            if d.name == DEVICE_NAME:
                target = d

        if target:
            print("Device found, connecting...")
            try:
                client = BleakClient(target.address)
                await client.connect()

                if client.is_connected:
                    print("Connected!")
                    return client

            except Exception as e:
                print("Connection failed:", e)

        print("Retry in 2 seconds...")
        await asyncio.sleep(2)


async def main():
    while True:
        client = await connect_device()

        try:
            while client.is_connected:
                msg = input(">> ")
                await client.write_gatt_char(UART_TX_UUID, msg.encode())

        except Exception as e:
            print("Disconnected:", e)

        print("Reconnecting...")

asyncio.run(main())