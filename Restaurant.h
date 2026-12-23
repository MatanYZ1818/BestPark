#pragma once
#include "CommercialFacility.h"

class Restaurant : public virtual CommercialFacility
{
private:
    char** menuItems;
    int* menuPrices;
    int menuSize;

protected:
    bool purchaseFood(Visitor& visitor, int foodIndex);

public:
    Restaurant(const Park& park, const char* name,
               const char* const* menuItems, const int* menuPrices, int menuSize);
    ~Restaurant() override;

    const char* getFacilityType() const override;
    int getItemCount() const override;
    const char* getItemName(int index) const override;
    int getItemPrice(int index) const override;
    bool isAvailable(int index) const override; // All valid menu items are available.
    bool purchase(Visitor& visitor, int index) override;
};
