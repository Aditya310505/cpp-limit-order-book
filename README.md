# Low-Latency C++ Limit Order Book (LOB) Matching Engine

A compact, deterministic C++17 Limit Order Book and matching engine simulating NSE NIFTY Futures order execution with strict **Price-Time Priority (FIFO)**.

## Key Features & Data Structures
* **Sorted Price Levels (`std::map`):** Uses `std::greater<double>` for Bids (highest price first) and ascending order for Asks (lowest price first) to maintain O(1) top-of-book access and \(O(\log N)\) insertion.
* **FIFO Queue Enforcement (`std::deque`):** Preserves strict time priority for multiple orders resting at the exact same price level.
* **Sweep & Partial Fill Matching:** Automatically matches aggressive incoming orders across multiple ask/bid levels and cleans up depleted price buckets.

## Sample Execution Output
```text
--- NIFTY Futures Top of Order Book ---
Best Ask : INR 24005 (75 qty)
Best Bid : INR 24000 (50 qty)
Spread   : INR 5
---------------------------------------

Incoming Aggressive BUY Order: 100 qty @ INR 24010.0...
[TRADE EXECUTED] Qty: 75 @ INR 24005 (Buy ID #105 vs Sell ID #102)
[TRADE EXECUTED] Qty: 25 @ INR 24010 (Buy ID #105 vs Sell ID #101)
