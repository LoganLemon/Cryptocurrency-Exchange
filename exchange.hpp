#pragma once

#include <iostream>
#include <string>

#include "utility.hpp"

class Exchange { // Class for storing and performing operations on a cryptocurrency exchange.
    private:
        Accounts ListOfAccounts;
        std::vector<Trade> Trades; // Stores all Class Trade's that occur on exchange.
        std::vector<Order> Open_Orders; // Stores all Class Order's that are currently unfilled on exchange.
        static int nextOrderId; // Static counter for unique order IDs
    public:
        std::vector<Order> Filled_Orders; // Stores all Class Order's that were previously filled on exchange.
        void MakeDeposit(const std::string &username, const std::string &asset, int amount); // Attempts to make a deposit into user account. If failed, function returns false.
        void PrintUserPortfolios(std::ostream &os) const;
        bool MakeWithdrawal(const std::string &username, const std::string &asset, int amount); // Attempts to make a withdrawal from user account. If failed, function returns false.
        bool AddOrder(const Order &order);
        bool LegalOrder(const Order &order); //Additional
        bool MakeTrade(const Order &taker, Order &maker); //Additional
        bool TryFillOrder(const Order &order); //Additional
        void PrintUsersOrders(std::ostream &os) const;
        void PrintTradeHistory(std::ostream &os) const;
        void PrintBidAskSpread(std::ostream &os) const;
        // Order cancellation methods
        bool CancelOrder(int orderId, const std::string& username);
        bool CancelOrder(const std::string& username, const std::string& asset, int amount, int price);
        void PrintOrderIds(std::ostream& os) const;
        void RefundCancelledOrder(const Order& order);
        static int getNextOrderId();
};