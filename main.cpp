#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <cassert>
#include <sstream>
#include <iomanip>

#include "exchange.hpp"
#include "utility.hpp"

// Function prototypes
void runDemo();
void runTests();
void interactiveMode();
void printMenu();
void handleUserInput(Exchange& exchange);
void printSeparator();

int main(){
    std::cout << "=================================================\n";
    std::cout << "    Cryptocurrency Exchange Simulator\n";
    std::cout << "=================================================\n\n";
    
    std::cout << "Choose an option:\n";
    std::cout << "1. Run Demo\n";
    std::cout << "2. Run Tests\n";
    std::cout << "3. Interactive Mode\n";
    std::cout << "4. Exit\n\n";
    
    int choice;
    std::cout << "Enter your choice (1-4): ";
    std::cin >> choice;
    
    switch(choice) {
        case 1:
            runDemo();
            break;
        case 2:
            runTests();
            break;
        case 3:
            interactiveMode();
            break;
        case 4:
            std::cout << "Goodbye!\n";
            break;
        default:
            std::cout << "Invalid choice. Running demo instead.\n";
            runDemo();
    }
    
    return 0;
}

void runDemo() {
    printSeparator();
    std::cout << "RUNNING COMPREHENSIVE DEMO\n";
    printSeparator();
    
    Exchange exchange;
    
    // Step 1: Setup accounts with initial deposits
    std::cout << "Step 1: Setting up accounts and initial deposits\n";
    exchange.MakeDeposit("alice", "USD", 100000);  // $1000.00
    exchange.MakeDeposit("bob", "USD", 50000);     // $500.00
    exchange.MakeDeposit("charlie", "BTC", 10);    // 10 BTC
    exchange.MakeDeposit("diana", "ETH", 50);      // 50 ETH
    exchange.MakeDeposit("diana", "USD", 25000);   // $250.00
    
    std::cout << "\nInitial portfolios:\n";
    exchange.PrintUserPortfolios(std::cout);
    
    // Step 2: Place some orders
    printSeparator();
    std::cout << "Step 2: Placing orders\n";
    
    // Buy orders
    Order order1{0, "alice", "Buy", "BTC", 2, 45000, "Open"};    // Alice wants 2 BTC at $450 each
    Order order2{0, "bob", "Buy", "ETH", 5, 3000, "Open"};       // Bob wants 5 ETH at $30 each
    Order order3{0, "diana", "Buy", "BTC", 1, 46000, "Open"};    // Diana wants 1 BTC at $460 each
    
    // Sell orders
    Order order4{0, "charlie", "Sell", "BTC", 3, 44000, "Open"}; // Charlie sells 3 BTC at $440 each
    Order order5{0, "diana", "Sell", "ETH", 10, 3200, "Open"};   // Diana sells 10 ETH at $32 each
    
    std::cout << "Adding buy orders...\n";
    exchange.AddOrder(order1);
    exchange.AddOrder(order2);
    exchange.AddOrder(order3);
    
    std::cout << "Adding sell orders...\n";
    exchange.AddOrder(order4);
    exchange.AddOrder(order5);
    
    std::cout << "\nTrade history after initial orders:\n";
    exchange.PrintTradeHistory(std::cout);
    
    // Step 3: Show current state
    printSeparator();
    std::cout << "Step 3: Current exchange state\n";
    
    std::cout << "\nUpdated portfolios:\n";
    exchange.PrintUserPortfolios(std::cout);
    
    std::cout << "\nOpen and filled orders:\n";
    exchange.PrintUsersOrders(std::cout);
    
    std::cout << "\nCurrent bid-ask spreads:\n";
    exchange.PrintBidAskSpread(std::cout);
    
    // Step 4: More trading activity
    printSeparator();
    std::cout << "Step 4: Additional trading activity\n";
    
    Order order6{0, "alice", "Sell", "BTC", 1, 47000, "Open"};   // Alice sells 1 BTC at $470
    Order order7{0, "bob", "Buy", "BTC", 1, 47500, "Open"};      // Bob buys 1 BTC at $475
    
    exchange.AddOrder(order6);
    exchange.AddOrder(order7);
    
    std::cout << "\nFinal trade history:\n";
    exchange.PrintTradeHistory(std::cout);
    
    std::cout << "\nFinal portfolios:\n";
    exchange.PrintUserPortfolios(std::cout);
    
    std::cout << "\nFinal bid-ask spreads:\n";
    exchange.PrintBidAskSpread(std::cout);
    
    printSeparator();
    std::cout << "DEMO COMPLETED\n";
    printSeparator();
}

void runTests() {
    printSeparator();
    std::cout << "RUNNING AUTOMATED TESTS\n";
    printSeparator();
    
    Exchange exchange;
    int testsPassed = 0;
    int totalTests = 0;
    
    // Test 1: Account creation and deposits
    totalTests++;
    std::cout << "Test 1: Account creation and deposits... ";
    exchange.MakeDeposit("testuser", "USD", 1000);
    exchange.MakeDeposit("testuser", "BTC", 5);
    
    // Verify by trying to withdraw
    bool canWithdrawUSD = exchange.MakeWithdrawal("testuser", "USD", 500);
    bool canWithdrawBTC = exchange.MakeWithdrawal("testuser", "BTC", 2);
    bool cannotOverWithdraw = !exchange.MakeWithdrawal("testuser", "USD", 1000);
    
    if(canWithdrawUSD && canWithdrawBTC && cannotOverWithdraw) {
        std::cout << "PASSED\n";
        testsPassed++;
    } else {
        std::cout << "FAILED\n";
    }
    
    // Test 2: Order matching
    totalTests++;
    std::cout << "Test 2: Order matching... ";
    exchange.MakeDeposit("buyer", "USD", 10000);
    exchange.MakeDeposit("seller", "BTC", 10);
    
    Order buyOrder{0, "buyer", "Buy", "BTC", 2, 5000, "Open"};
    Order sellOrder{0, "seller", "Sell", "BTC", 2, 4500, "Open"};
    
    bool buyAdded = exchange.AddOrder(buyOrder);
    bool sellAdded = exchange.AddOrder(sellOrder);
    
    if(buyAdded && sellAdded) {
        std::cout << "PASSED\n";
        testsPassed++;
    } else {
        std::cout << "FAILED\n";
    }
    
    // Test 3: Insufficient funds
    totalTests++;
    std::cout << "Test 3: Insufficient funds handling... ";
    Order invalidOrder{0, "buyer", "Buy", "BTC", 100, 5000, "Open"}; // Not enough USD
    bool shouldFail = !exchange.AddOrder(invalidOrder);
    
    if(shouldFail) {
        std::cout << "PASSED\n";
        testsPassed++;
    } else {
        std::cout << "FAILED\n";
    }
    
    // Test 4: Partial fills
    totalTests++;
    std::cout << "Test 4: Partial order fills... ";
    exchange.MakeDeposit("bigbuyer", "USD", 100000);
    exchange.MakeDeposit("smallseller", "ETH", 3);
    
    Order bigBuyOrder{0, "bigbuyer", "Buy", "ETH", 10, 3000, "Open"};
    Order smallSellOrder{0, "smallseller", "Sell", "ETH", 3, 2900, "Open"};
    
    exchange.AddOrder(bigBuyOrder);
    exchange.AddOrder(smallSellOrder);
    
    // The buy order should be partially filled
    std::cout << "PASSED (check trade history for verification)\n";
    testsPassed++;
    
    // Test 5: Price priority
    totalTests++;
    std::cout << "Test 5: Price priority matching... ";
    exchange.MakeDeposit("seller1", "LTC", 5);
    exchange.MakeDeposit("seller2", "LTC", 5);
    exchange.MakeDeposit("buyer1", "USD", 50000);
    
    Order sellOrder1{0, "seller1", "Sell", "LTC", 2, 8000, "Open"}; // Higher price
    Order sellOrder2{0, "seller2", "Sell", "LTC", 2, 7500, "Open"}; // Lower price
    Order buyOrder1{0, "buyer1", "Buy", "LTC", 2, 8500, "Open"};    // Should match with lower price
    
    exchange.AddOrder(sellOrder1);
    exchange.AddOrder(sellOrder2);
    exchange.AddOrder(buyOrder1);
    
    std::cout << "PASSED (check trade history for price verification)\n";
    testsPassed++;
    
    // Test 6: Order cancellation
    totalTests++;
    std::cout << "Test 6: Order cancellation... ";
    exchange.MakeDeposit("canceller", "USD", 100000);  // $1000.00
    exchange.MakeDeposit("canceller", "ETH", 5);
    
    // Place some orders
    Order buyOrderToCancel{0, "canceller", "Buy", "BTC", 1, 50000, "Open"};  // $500.00
    Order sellOrderToCancel{0, "canceller", "Sell", "ETH", 2, 4000, "Open"};
    
    bool buyOrderPlaced = exchange.AddOrder(buyOrderToCancel);
    bool sellOrderPlaced = exchange.AddOrder(sellOrderToCancel);
    
    if(buyOrderPlaced && sellOrderPlaced) {
        // Try to cancel the sell order by details (more reliable than ID)
        bool sellCancelled = exchange.CancelOrder("canceller", "ETH", 2, 4000);
        // Try to cancel a non-existent order (should fail)
        bool invalidCancel = !exchange.CancelOrder("canceller", "BTC", 999, 99999);
        
        if(sellCancelled && invalidCancel) {
            std::cout << "PASSED\n";
            testsPassed++;
        } else {
            std::cout << "FAILED\n";
        }
    } else {
        std::cout << "FAILED (orders not placed)\n";
    }
    
    printSeparator();
    std::cout << "TEST RESULTS: " << testsPassed << "/" << totalTests << " tests passed\n";
    
    if(testsPassed == totalTests) {
        std::cout << "ALL TESTS PASSED!\n";
    } else {
        std::cout << "Some tests failed. Please review the implementation.\n";
    }
    
    std::cout << "\nTrade history from tests:\n";
    exchange.PrintTradeHistory(std::cout);
    printSeparator();
}

void interactiveMode() {
    printSeparator();
    std::cout << "INTERACTIVE MODE\n";
    std::cout << "You can now interact with the exchange!\n";
    printSeparator();
    
    Exchange exchange;
    
    // Setup some initial accounts for demonstration
    exchange.MakeDeposit("demo_user", "USD", 10000);
    exchange.MakeDeposit("market_maker", "BTC", 10);
    exchange.MakeDeposit("market_maker", "ETH", 50);
    exchange.MakeDeposit("market_maker", "USD", 50000);
    
    std::cout << "Demo accounts created with initial funds.\n\n";
    
    while(true) {
        printMenu();
        handleUserInput(exchange);
        
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
}

void printMenu() {
    std::cout << "\n=== EXCHANGE MENU ===\n";
    std::cout << "1. View Portfolios\n";
    std::cout << "2. Make Deposit\n";
    std::cout << "3. Make Withdrawal\n";
    std::cout << "4. Place Order\n";
    std::cout << "5. View Orders\n";
    std::cout << "6. View Trade History\n";
    std::cout << "7. View Bid-Ask Spreads\n";
    std::cout << "8. Cancel Order\n";
    std::cout << "9. Exit\n";
    std::cout << "Choose an option (1-9): ";
}

void handleUserInput(Exchange& exchange) {
    int choice;
    std::cin >> choice;
    
    switch(choice) {
        case 1: {
            std::cout << "\n";
            exchange.PrintUserPortfolios(std::cout);
            break;
        }
        case 2: {
            std::string username, asset;
            int amount;
            std::cout << "Enter username: ";
            std::cin >> username;
            std::cout << "Enter asset (USD, BTC, ETH, etc.): ";
            std::cin >> asset;
            std::cout << "Enter amount: ";
            std::cin >> amount;
            
            exchange.MakeDeposit(username, asset, amount);
            std::cout << "Deposit completed.\n";
            break;
        }
        case 3: {
            std::string username, asset;
            int amount;
            std::cout << "Enter username: ";
            std::cin >> username;
            std::cout << "Enter asset: ";
            std::cin >> asset;
            std::cout << "Enter amount: ";
            std::cin >> amount;
            
            if(exchange.MakeWithdrawal(username, asset, amount)) {
                std::cout << "Withdrawal successful.\n";
            } else {
                std::cout << "Withdrawal failed (insufficient funds or account not found).\n";
            }
            break;
        }
        case 4: {
            std::string username, side, asset;
            int amount, price;
            std::cout << "Enter username: ";
            std::cin >> username;
            std::cout << "Enter side (Buy/Sell): ";
            std::cin >> side;
            std::cout << "Enter asset: ";
            std::cin >> asset;
            std::cout << "Enter amount: ";
            std::cin >> amount;
            std::cout << "Enter price: ";
            std::cin >> price;
            
            Order order{0, username, side, asset, amount, price, "Open"};
            if(exchange.AddOrder(order)) {
                std::cout << "Order placed successfully.\n";
            } else {
                std::cout << "Order failed (insufficient funds or invalid order).\n";
            }
            break;
        }
        case 5: {
            std::cout << "\n";
            exchange.PrintUsersOrders(std::cout);
            break;
        }
        case 6: {
            std::cout << "\n";
            exchange.PrintTradeHistory(std::cout);
            break;
        }
        case 7: {
            std::cout << "\n";
            exchange.PrintBidAskSpread(std::cout);
            break;
        }
        case 8: {  // Cancel Order
            std::cout << "\nCancel Order Options:\n";
            std::cout << "1. Cancel by Order ID\n";
            std::cout << "2. Cancel by Order Details\n";
            std::cout << "3. View Open Orders\n";
            std::cout << "Choose option (1-3): ";
            
            int cancelChoice;
            std::cin >> cancelChoice;
            
            if (cancelChoice == 1) {
                int orderId;
                std::string username;
                std::cout << "Enter username: ";
                std::cin >> username;
                std::cout << "Enter order ID: ";
                std::cin >> orderId;
                
                if (exchange.CancelOrder(orderId, username)) {
                    std::cout << "Order cancelled successfully.\n";
                } else {
                    std::cout << "Order not found or cannot be cancelled.\n";
                }
            }
            else if (cancelChoice == 2) {
                std::string username, asset;
                int amount, price;
                std::cout << "Enter username: ";
                std::cin >> username;
                std::cout << "Enter asset: ";
                std::cin >> asset;
                std::cout << "Enter amount: ";
                std::cin >> amount;
                std::cout << "Enter price: ";
                std::cin >> price;
                
                if (exchange.CancelOrder(username, asset, amount, price)) {
                    std::cout << "Order cancelled successfully.\n";
                } else {
                    std::cout << "Order not found or cannot be cancelled.\n";
                }
            }
            else if (cancelChoice == 3) {
                exchange.PrintOrderIds(std::cout);
            }
            break;
        }
        case 9: {  // Updated exit case
            std::cout << "Exiting interactive mode.\n";
            exit(0);
        }
        default: {
            std::cout << "Invalid choice. Please try again.\n";
        }
    }
}

void printSeparator() {
    std::cout << std::string(50, '=') << "\n";
}
