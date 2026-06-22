# Real-Time Order Matching Engine & Quantitative Pipeline

A high-performance trading pipeline featuring a low-latency Limit Order Book (LOB) core written in C++, integrated with a live quantitative signal generator written in Python. 

The system streams live 24/7 cryptocurrency data using the Yahoo Finance API, computes technical indicators, and pipes synthetic order flows instantly into the C++ backend via a cross-language subprocess architecture.

---

## 🚀 Key Features & Architecture

* **Price-Time Priority (FIFO):** The C++ matching engine stores bids and asks in self-balancing sorted maps grouped by price levels, ensuring strict execution order based on exchange priorities.
* **Fixed-Point Precision Engine:** Avoids floating-point rounding hazards by automatically scaling all asset prices into 64-bit integers (`int64_t`), guaranteeing absolute mathematical precision during trades.
* **O(1) Order Cancellations:** Uses a central hash map lookup storing iterators to stable doubly-linked lists (`std::list`), allowing targeted order cancellations in constant time without costly linear scans.
* **Cross-Language Subprocess Pipeline:** Python handles the heavy high-level data handling and math, while streaming text-serialized order structures directly into the C++ process standard input (`cin`) for rapid matching.

---

## 🛠️ Technology Stack

* **Backend:** C++17 (Optimized with `-O3` flags)
* **Ingestion & Strategy:** Python 3
* **Libraries:** `yfinance`, `pandas`, `numpy`

---

## 💻 Getting Started

### Prerequisites
Make sure you have a C++ compiler (like `g++`) and Python installed. 

Install the required Python data science libraries:
```bash
pip install yfinance pandas numpy
