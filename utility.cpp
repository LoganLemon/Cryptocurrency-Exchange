#include <algorithm>
#include <limits>

#include "utility.hpp"


bool Order::operator==(const Order &other) const{
    return side == other.side &&
        asset == other.asset &&
        amount == other.amount &&
        price == other.price &&
        username == other.username;
}
std::ostream& operator<<(std::ostream &os, const Order &o){
    os << "[ID:" << o.orderId << "] " << o.side << " " << o.amount << " " 
       << o.asset << " at " << o.price << " USD by " << o.username 
       << " [" << o.status << "]";
    return os;
}
std::ostream& operator<<(std::ostream &os, const Trade &t){
    os << t.buyer_username << " Bought " << t.amount << " of " << t.asset <<
            " From " << t.seller_username << " for " << t.price << " USD";
    return os;
}

std::string Spread::GetBuyPrice(){
    if(buy_price == 0 || buy_price == std::numeric_limits<int>::lowest()){
        return "NA";
    }
    else{
        return std::to_string(buy_price);
    }
}
std::string Spread::GetSellPrice(){
    if(sell_price == 0 || sell_price == std::numeric_limits<int>::max()){
        return "NA";
    }
    else{
        return std::to_string(sell_price);
    }
}
Account& Accounts::GetAccount(std::string const &username){
    for(Account &account : accounts){
        if(account.username == username){
            return account;
        }
    }
    throw std::out_of_range("Account not found" + username);
}
std::vector<Account> Accounts::GetAccounts() const{
    return accounts;
}
void Accounts::MakeAccount(std::string const &username){
    accounts.push_back(Account{username});
}
bool Accounts::AccountExists(std::string const &username){
    for(const Account &account : accounts){
        if(account.username == username){
            return true;
        }
    }
    return false;
}
void Accounts::ModifyAsset(std::string const &username, std::string const &asset, int const &amount){
    Account &account{GetAccount(username)};

    for(Asset &a : account.Assets){
        if(a.ticker == asset){
            a.amount += amount;
            return;
        }
    }
    account.Assets.push_back({asset, amount});
}
bool Accounts::HasFunds(std::string const &username, std::string const &asset, int const &amount){
    Account account{GetAccount(username)};

    if(account.Assets.size() > 0){
        for(const Asset &ta : account.Assets){
            if(ta.ticker == asset && ta.amount >= amount){
                return true;
            }
        }
    }
    return false;
}