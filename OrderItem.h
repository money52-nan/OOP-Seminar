#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <string>

using namesapce std;

class OrderItem {
private:
    Product product;
    int quantity;

public:
    OrderItem(Product product, int quantity) 
        : product(product), quantity(quantity) {}

    Product getProduct() const { return product; }
    int getQuantity() const { return quantity; }

    double getSubTotal() const {
        return product.getOriginalPrice() * quantity;
    }
};

#endif
