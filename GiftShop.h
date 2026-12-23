#pragma once
#include "CommercialFacility.h"

class GiftShop : public virtual CommercialFacility
{
private:
    char** products;
    int* productPrices;
    int* stock;
    int productCount;

protected:
    bool purchaseProduct(Visitor& visitor, int productIndex);

public:
    GiftShop(const Park& park, const char* name,
             const char* const* products, const int* productPrices,
             const int* stock, int productCount);
    ~GiftShop() override;

    const char* getFacilityType() const override;
    int getItemCount() const override;
    const char* getItemName(int index) const override;
    int getItemPrice(int index) const override;
	// isAvailable: Requires positive stock. 
    // Assumes index is valid and if not throws exception.
    bool isAvailable(int index) const override;
    bool purchase(Visitor& visitor, int index) override;
};
