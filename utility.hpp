#pragma once

#include <iostream>
#include <string>
#include <vector>

struct Order{
    int orderId = 0;           // Unique identifier for the order
    std::string username;
    std::string side;  // Can be "Buy" or "Sell"
    std::string asset;
    int amount;
    int price;
    std::string status = "Open";    // "Open", "Filled", "Cancelled"

    bool operator==(const Order &other) const;
    friend std::ostream& operator<<(std::ostream &os, const Order &);
};

struct Trade{
  std::string buyer_username;
  std::string seller_username;
  std::string asset;
  int amount;
  int price;

  friend std::ostream& operator<<(std::ostream &os, const Trade &);
};

struct Asset{
    std::string ticker;
    int amount;
};

struct Account{ // Class for storing information relating to a specific user's account.
    std::string username;
    std::vector<Asset> Assets{{"USD", 0}};
};

struct Spread{ // Struct for storing the buy/sell spread on a given asset.
    std::string asset;
    int buy_price{0};
    int sell_price{0};

    std::string GetBuyPrice();
    std::string GetSellPrice();
};

class Accounts{ // Class for storing and performing operations on Class account's.
    private:
        std::vector<Account> accounts;
    public:
        Account& GetAccount(std::string const &);
        std::vector<Account> GetAccounts() const;
        void MakeAccount(std::string const &);
        bool AccountExists(std::string const &);
        void ModifyAsset(std::string const &, std::string const &, int const &);
        bool HasFunds(std::string const &, std::string const &, int const &);
};