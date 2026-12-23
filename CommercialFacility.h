#pragma once

class Park;
class Visitor;

class CommercialFacility
{
private:
    char* name;
    const Park& park;

protected:
    CommercialFacility(const Park& park, const char* name);
    bool isRegisteredCustomer(const Visitor& visitor) const;

public:
    CommercialFacility(const CommercialFacility&) = delete;
    CommercialFacility& operator=(const CommercialFacility&) = delete;
    virtual ~CommercialFacility();

    const char* getName() const;
    const Park& getPark() const;
    virtual const char* getFacilityType() const = 0;

    // Every public index refers to this object's complete catalog, starting at 0.
    virtual int getItemCount() const = 0;
    virtual const char* getItemName(int index) const = 0;
    virtual int getItemPrice(int index) const = 0; // Whole agorot.
    virtual bool isAvailable(int index) const = 0;
    virtual bool purchase(Visitor& visitor, int index) = 0;
};
