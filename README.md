# Cryptocurrency Exchange Engine

A C++23 console application that models the backend logic of a cryptocurrency exchange. It supports account balances, limit-order placement and cancellation, price-time-priority matching, trade history, and bid-ask spread reporting.

> **Repository scope:** This repository contains the C++ exchange engine. A separate Python Discord client integrated with the engine through pybind11 during development; that integration is not included in this public repository.

## Highlights

- Multi-user account and portfolio management for USD and crypto assets
- Limit buy and sell orders with balance validation
- Price-time-priority order matching with partial fills
- Order cancellation and reserved-fund refunds
- Trade history, open-order views, and bid-ask spread reporting
- Built-in demo, test, and interactive console modes

## Run locally

### Requirements

- A C++23-compatible compiler (`g++` or `clang++`)
- `make` is optional

### Build and run

From the repository root:

```bash
./build.sh
./Simulator
```

Alternatively, compile directly:

```bash
g++ -std=c++23 -Wall -o Simulator main.cpp exchange.cpp utility.cpp
./Simulator
```

The application starts with a menu:

1. **Run Demo** — executes a sample trading scenario
2. **Run Tests** — runs the engine's built-in assertions
3. **Interactive Mode** — manage accounts, balances, orders, and reports from the console

To remove the compiled binary:

```bash
make clean
```

## Matching behavior

The engine uses price-time priority:

- Buy orders match the lowest-priced eligible sell orders first.
- Sell orders match the highest-priced eligible buy orders first.
- A trade executes at the resting order's price.
- Orders remain open when only partially filled.

Prices are stored as integer USD cents to avoid floating-point precision issues.

## Project structure

```text
main.cpp       Console application, demos, and built-in tests
exchange.hpp   Exchange engine interface
exchange.cpp   Order, account, matching, and reporting logic
utility.hpp    Domain data structures
utility.cpp    Supporting utilities and output operators
build.sh       Build helper
makefile       Build and clean targets
```

## License

Licensed under the [MIT License](LICENSE).
