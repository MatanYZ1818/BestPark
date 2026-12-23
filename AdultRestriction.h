#pragma once
#include "RideRestriction.h"

class AdultRestriction : public RideRestriction
{
private:
    int minAge;
    float minHeightCm;

public:
    AdultRestriction(int minAge, float minHeightCm);
    int getMinAge() const;
    float getMinHeightCm() const;
    bool isSatisfiedBy(const Visitor& visitor) const override;
    Type getRestrictionType() const override;
};
