#pragma once
#include "RideRestriction.h"

class ChildRestriction : public RideRestriction
{
private:
    int maxAge;
    float maxHeightCm;

public:
    ChildRestriction(int maxAge, float maxHeightCm);
    int getMaxAge() const;
    float getMaxHeightCm() const;
    bool isSatisfiedBy(const Visitor& visitor) const override;
    Type getRestrictionType() const override;
};
