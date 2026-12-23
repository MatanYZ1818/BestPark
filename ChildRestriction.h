#pragma once
#include "RideRestriction.h"

class ChildRestriction : public RideRestriction
{
private:
    int maxAge;

public:
    ChildRestriction(int maxAge, float maxHeightCm);
    int getMaxAge() const;
    bool isSatisfiedBy(const Visitor& visitor) const override;
    Type getRestrictionType() const override;
};
