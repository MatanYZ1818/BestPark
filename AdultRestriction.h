#pragma once
#include "RideRestriction.h"

class AdultRestriction : public RideRestriction
{
private:
    float minHeightCm;

public:
    AdultRestriction(int minAge, float minHeightCm);
    float getMinHeightCm() const;
    bool isSatisfiedBy(const Visitor& visitor) const override;
    Type getRestrictionType() const override;
};
