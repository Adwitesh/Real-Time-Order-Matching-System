import subprocess
import time
import yfinance as yf
cpp_process = subprocess.Popen(
    ["./matcher"],
    stdin=subprocess.PIPE,
    text=True,
    bufsize=1,
)

ticker = "BTC-USD"
order_id = 1

print(f"[*] Starting trading pipeline for {ticker}...")

try:
    while True:
        data = yf.download(
            tickers=ticker, period="1d", interval="1m", progress=False
        )

        if len(data) >= 5:
            data["SMA_3"] = data["Close"].rolling(window=3).mean()
            data["SMA_5"] = data["Close"].rolling(window=5).mean()

            latest_close = float(data["Close"].to_numpy().flatten()[-1])
            sma_3 = float(data["SMA_3"].to_numpy().flatten()[-1])
            sma_5 = float(data["SMA_5"].to_numpy().flatten()[-1])

            cpp_price = int(latest_close * 10000)
            qty = 100

            print(
                f"[LIVE TICK] Price: {latest_close:.2f} | SMA3: {sma_3:.2f} | SMA5: {sma_5:.2f}"
            )

            if sma_3 > sma_5:
                print(f"  -> Sending BUY order {order_id}")
                cpp_process.stdin.write(f"{order_id} 0 {cpp_price} {qty}\n")
                order_id += 1
            elif sma_3 < sma_5:
                print(f"  -> Sending SELL order {order_id}")
                cpp_process.stdin.write(f"{order_id} 1 {cpp_price} {qty}\n")
                order_id += 1

        time.sleep(15)

except KeyboardInterrupt:
    print("\n[-] Stopping pipeline.")
    cpp_process.terminate()