#include <iostream>
#include <cstdint>
#include <vector>
#include <format>
#include <stdexcept>

enum class Side{    
    Buy,
    Sell
};

using Price = std::int32_t;
using Quantity = std::uint32_t;
using OrderId = std::uint64_t;

struct Level{
    Price price_;
    Quantity quantity_;
};

using Levels = std::vector<Level>;

class OrderBookLevels{
    public:
        OrderBookLevels(const Levels& bids, const Levels& asks):
            bids_{bids},
            asks_{asks} {};

        const Levels& GetBids() const {return bids_;}
        const Levels& GetAsks() const {return asks_;}
                
    private:
        Levels bids_;
        Levels asks_;
};

class Order{
    public:
        Order(OrderId order, Side side, Price price, Quantity quantity):
            orderId_{order},
            side_{side},
            price_{price},
            initQuantity_{quantity},
            remQuantity_{quantity}{};

        OrderId GetOrderId() const {return orderId_;}
        Side GetSide() const {return side_;}
        Price GetPrice() const {return price_;}
        Quantity GetInitQuantity() const {return initQuantity_;}
        Quantity GetRemQuantity() const {return remQuantity_;}
        Quantity GetFilledQuantity() const {return GetInitQuantity() - GetRemQuantity();}

        void Fill(Quantity quantity){
            if (quantity > GetRemQuantity()) throw std::logic_error(std::format("Order {} has a lower remaining quantity than {}", GetOrderId(), quantity));

            remQuantity_ -= quantity; 
        }

    private:
        OrderId orderId_;
        Side side_;
        Price price_;
        Quantity initQuantity_;
        Quantity remQuantity_;
};

int main(){
    return 0;
}