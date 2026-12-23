#pragma once

class Visitor;
class Ride;
class RideRestriction;
class CommercialFacility;

class Park
{
private:
    char* parkName;
    Visitor** visitors;
    int visitorCount, visitorCapacity;
    Ride** rides;
    int rideCount, rideCapacity;
    CommercialFacility** facilities;
    int facilityCount, facilityCapacity;

    // Shared insertion path for rides with and without restrictions.
    bool registerRide(const char* name, int capacity,
                      RideRestriction** rules, int count);
    void expandVisitors();
    void expandRides();
    void expandFacilities();

public:
    explicit Park(const char* name);
    Park(const Park&) = delete;
    Park& operator=(const Park&) = delete;
    ~Park(); // Destroy rides before the visitors they reference.

    // Park owns the registered objects and copies each name.
    bool addVisitor(Visitor& visitor);
    bool addRide(const char* name, int capacity);

    // Pass a new[] array of distinct, individually allocated rules.
    // Success transfers ownership and clears the caller's pointer.
    // On failure or exception the caller still owns the array and rules.
    bool addRide(const char* name, int capacity,
                 RideRestriction** restrictions, int restrictionCount);

    // Supply a newly allocated facility via a named base pointer.
    // Success transfers ownership. On failure the caller retains the pointer.
    bool addFacility(CommercialFacility& facility);

    // Search results are borrowed. A failed search returns nullptr.
    Visitor* findVisitorById(int id);

    //findVisitorById: Returns a pointer to the visitor with the given ID, or nullptr if not found.
    // Assumes id is in range' otherwise throws exception.
    const Visitor* findVisitorById(int id) const;
    Ride* findRideByName(const char* name);
    const Ride* findRideByName(const char* name) const;
    CommercialFacility* findFacilityByName(const char* name);
    const CommercialFacility* findFacilityByName(const char* name) const;

    // Unknown ID, unknown ride or failed eligibility returns false.
    bool joinQueue(int visitorId, const char* rideName);

    // Check object identity within this park, not just ID equality.
    bool isRegistered(const Visitor& visitor) const;

    const char* getName() const;
    int getVisitorCount() const;
    int getRideCount() const;
    int getFacilityCount() const;
    const Visitor& getVisitor(int index) const;
    const Ride& getRide(int index) const;
    const CommercialFacility& getFacility(int index) const;
};
