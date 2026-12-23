#pragma once

class Visitor;
class RideRestriction;

class Ride
{
    friend class Park;

private:
    char* name = nullptr;
    int capacity;
    Visitor** waitingVisitors; // Own only the pointer array.
    int waitingCount, queueCapacity;
    RideRestriction** restrictions; // Own the transferred array and each rule.
    int restrictionCount;

    void setName(const char* name);
    void setCapacity(int capacity);

    // No rules means (nullptr, 0). Reject null entries, duplicate types and Adult + Child.
    static bool validateRestrictions(const RideRestriction* const* rules, int count);

    Ride(const char* name, int capacity);
    // Park checks validateRestrictions first. Adopt rules only after allocation succeeds.
    // On construction failure the caller retains every rule.
    Ride(const char* name, int capacity,
         RideRestriction** restrictions, int restrictionCount);
    ~Ride();

    void expandQueue();
    bool meetsRestrictions(const Visitor& visitor) const;

    // Park::joinQueue has verified registration and eligibility.
    Ride& operator+=(Visitor& visitor);

public:
    Ride(const Ride&) = delete;
    Ride& operator=(const Ride&) = delete;

    const char* getName() const;
    int getCapacity() const;
    int getWaitingCount() const;
    int getRestrictionCount() const;
    const Visitor& getWaitingVisitor(int index) const;
    const RideRestriction& getRestriction(int index) const;

    // Requires all rules to pass and the visitor to be outside every queue.
    bool canEnter(const Visitor& visitor) const;

    int operateRide(); // Board in arrival order and clear each rider's queue flag.
    bool operator<(const Ride& other) const; // Compare waiting counts.
};
