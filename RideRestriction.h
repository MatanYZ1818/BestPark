#pragma once

class Visitor;

class RideRestriction
{
public:
    enum class Type { Adult, Child, Water };
    virtual ~RideRestriction() = default;
    virtual bool isSatisfiedBy(const Visitor& visitor) const = 0;
    virtual Type getRestrictionType() const = 0;
};
