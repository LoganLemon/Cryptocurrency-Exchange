# Cryptocurrency Exchange Simulator

A C++ simulation of a cryptocurrency exchange featuring order matching, portfolio management, and trading functionality.

## Features

- **Portfolio Management**: Deposit and withdraw cryptocurrencies and USD
- **Order Book**: Place buy and sell orders with price and quantity specifications
- **Order Matching Engine**: Automatically matches compatible orders with price-time priority
- **Trading History**: Track all completed trades and filled orders
- **Bid-Ask Spread**: Real-time display of market spreads for all assets
- **Multi-User Support**: Manage multiple user accounts simultaneously

## Project Structure

```
├── main.cpp         # Interactive demo and test examples
├── exchange.hpp     # Exchange class declaration
├── exchange.cpp     # Exchange class implementation
├── utility.hpp      # Data structures (Order, Trade, Account, etc.)
├── utility.cpp      # Utility functions and operators
├── makefile         # Build configuration
├── build.sh         # Build script
├── README.md        # Project documentation
├── CONTRIBUTING.md  # Contribution guidelines
├── LICENSE          # MIT License
└── .gitignore       # Git ignore rules
```

## Building the Project

### Prerequisites
- C++23 compatible compiler (GCC 11+ or Clang 14+)
- Make utility (optional, for convenience)

### Compilation

#### Option 1: Using build script (Recommended)
```bash
./build.sh
```

#### Option 2: Using Make
```bash
make
```

#### Option 3: Direct compilation
```bash
g++ -o Simulator main.cpp exchange.cpp utility.cpp -Wall -std=c++23
```

### Running
```bash
./Simulator
```

### Development Setup

#### Installing Dependencies

**Ubuntu/Debian:**
```bash
sudo apt update
sudo apt install build-essential
```

**CentOS/RHEL/Fedora:**
```bash
sudo yum groupinstall "Development Tools"
# or on newer versions:
sudo dnf groupinstall "Development Tools"
```

**macOS:**
```bash
xcode-select --install
```

**Arch Linux:**
```bash
sudo pacman -S base-devel
```

## Usage

### Running the Application

After building the project, run the simulator:

```bash
./Simulator
```

You'll see a menu with four options:

```
=================================================
    Cryptocurrency Exchange Simulator
=================================================

Choose an option:
1. Run Demo
2. Run Tests
3. Interactive Mode
4. Exit

Enter your choice (1-4):
```

### 1. Demo Mode

The demo showcases the exchange functionality with pre-configured scenarios:

- **Step 1**: Sets up multiple user accounts with initial deposits
- **Step 2**: Places various buy and sell orders
- **Step 3**: Shows portfolio updates after trades
- **Step 4**: Demonstrates additional trading activity

Example demo output:
```
User Portfolios (in alphabetical order):
alice's Portfolio: 1 BTC, 9950000 USD, 
bob's Portfolio: 4 BTC, 49000 USD, 

Trade History (in chronological order):
alice Bought 1 of BTC From bob for 49000 USD
```

### 2. Test Mode

Runs automated tests to verify exchange functionality:

- Account creation and deposits
- Order matching
- Insufficient funds handling
- Partial order fills
- Price priority matching

### 3. Interactive Mode

Provides a hands-on interface to interact with the exchange:

```
=== EXCHANGE MENU ===
1. View Portfolios
2. Make Deposit
3. Make Withdrawal
4. Place Order
5. View Orders
6. View Trade History
7. View Bid-Ask Spreads
8. Exit
```

#### Making a Deposit
```
Choose option: 2
Enter username: alice
Enter asset (USD, BTC, ETH, etc.): USD
Enter amount: 10000
```

#### Placing an Order
```
Choose option: 4
Enter username: alice
Enter side (Buy/Sell): Buy
Enter asset: BTC
Enter amount: 2
Enter price: 50000
```

#### Viewing Portfolios
```
Choose option: 1

User Portfolios (in alphabetical order):
alice's Portfolio: 10000 USD, 
```

### Order Types and Examples

#### Buy Order
- **Username**: Who is placing the order
- **Side**: "Buy"
- **Asset**: What cryptocurrency to buy (BTC, ETH, etc.)
- **Amount**: How many units to buy
- **Price**: Maximum price willing to pay per unit (in USD)

#### Sell Order
- **Username**: Who is placing the order
- **Side**: "Sell"
- **Asset**: What cryptocurrency to sell
- **Amount**: How many units to sell
- **Price**: Minimum price willing to accept per unit (in USD)

### Usage (For Developers)

#### 1. Making Deposits
```cpp
Exchange exchange;
exchange.MakeDeposit("alice", "USD", 10000);  // $100.00 (amounts in cents)
exchange.MakeDeposit("bob", "BTC", 5);        // 5 BTC
```

#### 2. Placing Orders
```cpp
Order buyOrder{"alice", "Buy", "BTC", 2, 50000};   // Buy 2 BTC at $500.00 each
Order sellOrder{"bob", "Sell", "BTC", 1, 49000};   // Sell 1 BTC at $490.00
exchange.AddOrder(buyOrder);
exchange.AddOrder(sellOrder);
```

#### 3. Viewing Data
```cpp
exchange.PrintUserPortfolios(std::cout);   // View all user portfolios
exchange.PrintUsersOrders(std::cout);      // View open and filled orders
exchange.PrintTradeHistory(std::cout);     // View all completed trades
exchange.PrintBidAskSpread(std::cout);     // View current market spreads
```

## Order Matching Logic

The exchange uses a price-time priority matching algorithm:

1. **Buy Orders**: Matched with the lowest-priced sell orders first
2. **Sell Orders**: Matched with the highest-priced buy orders first
3. **Price Determination**: 
   - For buy orders taking sell orders: Uses the sell order's price
   - For sell orders taking buy orders: Uses the buy order's price
4. **Partial Fills**: Orders can be partially filled if the matching order has insufficient quantity

## Data Structures

### Order
```cpp
struct Order {
    std::string username;  // Account owner
    std::string side;      // "Buy" or "Sell"
    std::string asset;     // Asset ticker (e.g., "BTC", "ETH")
    int amount;            // Quantity
    int price;             // Price per unit in USD
};
```

### Trade
```cpp
struct Trade {
    std::string buyer_username;
    std::string seller_username;
    std::string asset;
    int amount;
    int price;
};
```

### Account
```cpp
struct Account {
    std::string username;
    std::vector<Asset> Assets;  // Holdings including USD
};
```

## Example Output

```
User Portfolios (in alphabetical order):
alice's Portfolio: 1 BTC, 9950000 USD, 
bob's Portfolio: 4 BTC, 49000 USD, 

Trade History (in chronological order):
alice Bought 1 of BTC From bob for 49000 USD

Asset Bid Ask Spread (in alphabetical order):
BTC: Highest Open Buy = 50000 USD and Lowest Open Sell = NA USD
```

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add some amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Roadmap

- [ ] Add support for market orders
- [ ] Implement stop-loss and limit orders
- [ ] Add order cancellation functionality
- [ ] Integrate with real cryptocurrency price feeds
- [ ] Add web interface
- [ ] Implement fee structure
- [ ] Add order book depth visualization

## Technical Notes

- All prices are stored as integers (in USD cents for precision)
- The system uses C++23 features for modern syntax and performance
- Memory management follows RAII principles
- Exception handling for edge cases (insufficient funds, etc.)

## Contact

For questions or suggestions, please open an issue on GitHub.
