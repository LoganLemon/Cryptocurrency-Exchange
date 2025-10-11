#include <algorithm>
#include <numeric>
#include <limits>
#include <stdexcept>

#include "exchange.hpp"

// Initialize static member
int Exchange::nextOrderId = 1;

void Exchange::MakeDeposit(const std::string &username, const std::string &asset, int amount){
    if(!ListOfAccounts.AccountExists(username)){
        ListOfAccounts.MakeAccount(username);
    }

    ListOfAccounts.ModifyAsset(username, asset, amount);
}
bool Exchange::MakeWithdrawal(const std::string &username, const std::string &asset, int amount){
    try{
        if(ListOfAccounts.HasFunds(username, asset, amount)){
            ListOfAccounts.ModifyAsset(username, asset, -amount);
            return true;
        }
    }
    catch(std::out_of_range const &e){}
    return false;
}
void Exchange::PrintUserPortfolios(std::ostream &os) const{
    std::vector<Account> accounts{ListOfAccounts.GetAccounts()};
    auto start{accounts.begin()};
    auto end{accounts.end()};

    std::stable_sort(start, end, [](Account const &a, Account const &b){
        return a.username < b.username;
    });

    os << "User Portfolios (in alphabetical order):\n";

    for(Account account : accounts){
        std::stable_sort(account.Assets.begin(), account.Assets.end(), [](const Asset &a, const Asset &b){
            return a.ticker < b.ticker;
        });
        os << account.username << "'s Portfolio: ";

        for(Asset a : account.Assets){
            if(a.amount > 0){
                os << a.amount << " " << a.ticker <<", ";
            }
        }  
        os << '\n';
    }
}
bool Exchange::AddOrder(const Order &order){
    // Create a new order with ID and status
    Order newOrder = order;
    newOrder.orderId = getNextOrderId();
    newOrder.status = "Open";
    
    if(TryFillOrder(newOrder)){
        if(newOrder.side == "Sell"){
            MakeWithdrawal(newOrder.username, newOrder.asset, newOrder.amount);
        }
        else{
            MakeWithdrawal(newOrder.username, "USD", newOrder.amount * newOrder.price);
        }
        newOrder.status = "Filled";
        Filled_Orders.push_back(newOrder);
        return true;
    }
    else if(LegalOrder(newOrder)){
        if(newOrder.side == "Sell"){
            MakeWithdrawal(newOrder.username, newOrder.asset, newOrder.amount);
        }
        else{
            MakeWithdrawal(newOrder.username, "USD", newOrder.amount * newOrder.price);
        }
        Open_Orders.push_back(newOrder);
        return true;
    }

    return false;
}
bool Exchange::LegalOrder(const Order &order){
    Account &account = ListOfAccounts.GetAccount(order.username);

    if(order.side == "Sell"){
        for(Asset &a : account.Assets){
            if(a.ticker == order.asset){
                return order.amount <= a.amount;
            }
        }
    }
    else{
        for(Asset &a : account.Assets){
            if(a.ticker == "USD"){
                return a.amount >= order.amount * order.price;
            }
        }
    }

    return false;
}
bool Exchange::MakeTrade(const Order &taker, Order &maker){
    int amount{std::min(taker.amount, maker.amount)};
    bool complete_trade{false};
    auto it{std::find(Open_Orders.begin(), Open_Orders.end(), maker)};

    if(maker.side == "Buy" && maker.price >= taker.price){
        int price{std::min(maker.price, taker.price)};
        complete_trade = true;
        Trades.push_back(Trade{maker.username, taker.username, maker.asset, amount, price});
        Filled_Orders.push_back(Order{0, maker.username, maker.side, maker.asset, amount, price, "Filled"});
        Filled_Orders.push_back(Order{0, taker.username, taker.side, taker.asset, amount, price, "Filled"});

        MakeDeposit(maker.username, maker.asset, amount);
        MakeDeposit(taker.username, "USD", amount * price);

    }
    else if(maker.side == "Sell" && maker.price <= taker.price){
        int price{std::max(maker.price, taker.price)};
        complete_trade = true;
        Trades.push_back(Trade{taker.username, maker.username, maker.asset, amount, price});
        Filled_Orders.push_back(Order{0, maker.username, maker.side, maker.asset, amount, price, "Filled"});
        Filled_Orders.push_back(Order{0, taker.username, taker.side, taker.asset, amount, price, "Filled"});

        MakeDeposit(maker.username, "USD", amount * price);
        MakeDeposit(taker.username, taker.asset, amount);
    }

    if(complete_trade){
        if(maker.amount > amount){
            maker.amount -= amount;
        }
        else{
            Open_Orders.erase(it);
        }
        if(taker.amount > amount){
            Order taker_{taker};
            taker_.amount -= amount;
            if(!TryFillOrder(taker_)){
                Open_Orders.push_back(taker_);
            }
        }
        
        return true;
    }

    return false;
}
bool Exchange::TryFillOrder(const Order &taker){
    bool nothing_assigned{true};
    Order *maker_ptr = nullptr;
    if(LegalOrder(taker)){
        for(Order &maker : Open_Orders){
            if(maker.asset == taker.asset && maker.side != taker.side){
                if(nothing_assigned){
                    maker_ptr = &maker;
                    nothing_assigned = false;
                }
                else{
                    if(taker.side == "Buy" && maker.price < maker_ptr->price){
                        maker_ptr = &maker;
                    }
                    else if(taker.side == "Sell" && maker.price > maker_ptr->price){
                        maker_ptr = &maker;
                    }
                }
            }
        }
        
        if(!nothing_assigned){
            return MakeTrade(taker, *maker_ptr);
        }
    }

    return false;
}
void Exchange::PrintUsersOrders(std::ostream &os) const{
    std::vector<Account> accounts{ListOfAccounts.GetAccounts()};
    auto start{accounts.begin()};
    auto end{accounts.end()};

    std::stable_sort(start, end, [](Account const &a, Account const &b){
        return a.username < b.username;
    });

    os << "Users Orders (in alphabetical order):\n";

    for(Account account : accounts){
        os << account.username << "'s Open Orders (in chronological order):\n";
        for(Order order: Open_Orders){
            if(account.username == order.username){
                os << order <<"\n";
            }
        }
        os << account.username << "'s Filled Orders (in chronological order):\n";
        for(Order order: Filled_Orders){
            if(account.username == order.username){
                os << order <<"\n";
            }
        }
    }
}
void Exchange::PrintTradeHistory(std::ostream &os) const{
    os << "Trade History (in chronological order):\n";

    for (Trade t : Trades){
        os << t << std::endl;
    }
}
void Exchange::PrintBidAskSpread(std::ostream &os) const{
    std::vector<Spread> bid_ask_spread;

    for(Order order: Open_Orders){
        auto it = std::find_if(bid_ask_spread.begin(), bid_ask_spread.end(), [order](const Spread &sp) {
        return sp.asset == order.asset;
        });
        if (it != bid_ask_spread.end()) {
            Spread &sp = *it;
            if (order.side == "Buy" && order.price >= sp.buy_price) {
                sp.buy_price = order.price;
            } else if (order.side == "Sell" && order.price <= sp.sell_price) {
                sp.sell_price = order.price;
            }
        } else {
            Spread s;
            s.asset = order.asset;
            s.buy_price = std::numeric_limits<int>::lowest();
            s.sell_price = std::numeric_limits<int>::max();
            if (order.side == "Buy") {
                s.buy_price = order.price;
            } else if (order.side == "Sell") {
                s.sell_price = order.price;
            }
            bid_ask_spread.push_back(s);
        }

    }

    std::stable_sort(bid_ask_spread.begin(), bid_ask_spread.end(), [](const Spread &a, const Spread &b){
        return a.asset < b.asset;
    });

    os << "Asset Bid Ask Spread (in alphabetical order):\n";
    for(Spread sp : bid_ask_spread){
        os << sp.asset << ": Highest Open Buy = " << sp.GetBuyPrice() << " USD and Lowest Open Sell = " << sp.GetSellPrice() << " USD\n";
    }
}

// Order cancellation methods
int Exchange::getNextOrderId() {
    return nextOrderId++;
}

bool Exchange::CancelOrder(int orderId, const std::string& username) {
    // Find the order in Open_Orders
    auto it = std::find_if(Open_Orders.begin(), Open_Orders.end(),
        [orderId, username](const Order& order) {
            return order.orderId == orderId && order.username == username;
        });
    
    if (it != Open_Orders.end()) {
        Order cancelledOrder = *it;
        cancelledOrder.status = "Cancelled";
        
        // Refund the locked funds
        RefundCancelledOrder(cancelledOrder);
        
        // Remove from open orders
        Open_Orders.erase(it);
        
        // Add to filled orders for history
        Filled_Orders.push_back(cancelledOrder);
        
        return true;
    }
    return false;
}

bool Exchange::CancelOrder(const std::string& username, const std::string& asset, 
                          int amount, int price) {
    // Find order by content (for backward compatibility)
    auto it = std::find_if(Open_Orders.begin(), Open_Orders.end(),
        [username, asset, amount, price](const Order& order) {
            return order.username == username && 
                   order.asset == asset && 
                   order.amount == amount && 
                   order.price == price;
        });
    
    if (it != Open_Orders.end()) {
        return CancelOrder(it->orderId, username);
    }
    return false;
}

void Exchange::RefundCancelledOrder(const Order& order) {
    if (order.side == "Sell") {
        // Refund the asset that was locked
        MakeDeposit(order.username, order.asset, order.amount);
    } else {
        // Refund the USD that was locked
        MakeDeposit(order.username, "USD", order.amount * order.price);
    }
}

void Exchange::PrintOrderIds(std::ostream& os) const {
    os << "Open Orders with IDs:\n";
    for (const Order& order : Open_Orders) {
        os << "ID: " << order.orderId << " - " << order << "\n";
    }
}