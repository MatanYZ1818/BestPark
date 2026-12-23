#pragma once
#include "Restaurant.h"
#include "GiftShop.h"

class CafeShop : public Restaurant, public GiftShop
{
private:
    // Validate the combined index and translate it once for the selected parent.
    // Throw std::out_of_range for an invalid index. Return true for food, false for merchandise.
    bool resolveItem(int index, int& localIndex) const;

public:
    // Reject a combined catalog size greater than INT_MAX.
    CafeShop(const Park& park, const char* name,
             const char* const* menuItems, const int* menuPrices, int menuSize,
             const char* const* products, const int* productPrices,
             const int* stock, int productCount);

    // Food first, then merchandise, including through either parent reference.
    const char* getFacilityType() const override;
    int getItemCount() const override;
	// getItemName, getItemPrice, isAvailable, purchase: Throws exception for an invalid index.
    const char* getItemName(int index) const override;
    int getItemPrice(int index) const override;
    bool isAvailable(int index) const override;
    bool purchase(Visitor& visitor, int index) override;
};
