# Theme Park — Part 1 project baseline
The instructor approved the project story. This revision covers the Part 1 headers and keeps the 11 classes, six operator overloads and eight menu actions.

## Completed design decisions

- [x] UML class diagram with 11 classes, including the CafeShop diamond.
- [x] Operator selection with six overloads using five distinct symbols, excluding assignment.
- [x] Main menu with eight operations plus Exit.
- [x] Class attributes, method declarations and ownership rules.

## Operators

| Expression | Meaning |
| --- | --- |
| `visitor += amount` | Add funds to the visitor’s balance. |
| `visitor -= amount` | Deduct funds from the visitor’s balance. |
| `visitor >= amount` | Check whether the balance covers the amount. |
| `visitor1 == visitor2` | Detect duplicate IDs in Park::addVisitor, regardless of balance. |
| `ride1 < ride2` | Check whether the first ride has fewer waiting visitors. |
| `ride += visitor` | Private operation used inside Park::joinQueue after validation. |

## Main menu

| Option | Operation | Behavior |
| --- | --- | --- |
| 1 | Add a ride | Enter the ride’s name and capacity and select any restrictions during creation. |
| 2 | Add a commercial facility | Choose Restaurant, GiftShop or CafeShop and enter its menu items or products as applicable. |
| 3 | Register a visitor | Enter visitor details and reject duplicate IDs. |
| 4 | Operate a ride | Board visitors in arrival order up to the ride’s capacity and remove them from the queue. |
| 5 | Join a ride’s queue | Check all restrictions and reject visitors already waiting in any queue before adding the visitor. |
| 6 | Compare rides | Show which ride has fewer waiting visitors or report a tie. |
| 7 | Make a purchase | Select food or merchandise. If the balance is insufficient, offer a top-up or cancellation. Recheck the balance before charging the visitor. |
| 8 | Display park information | Use a submenu to view visitors, rides, waiting lines and commercial facilities. |
| 0 | Exit | End the program. |

## Class diagram

The diagram shows stored fields and principal operations. The 11 headers contain the complete C++ declarations. Prices and balances use integer agorot. Heights use centimetres.

```mermaid
classDiagram
    class Park {
        -char* parkName
        -Visitor** visitors
        -int visitorCount
        -int visitorCapacity
        -Ride** rides
        -int rideCount
        -int rideCapacity
        -CommercialFacility** facilities
        -int facilityCount
        -int facilityCapacity
        +addVisitor()
        +addRide()
        +joinQueue()
        +addFacility()
        +isRegistered()
        +findVisitorById()
        +findRideByName()
        +findFacilityByName()
        +getVisitor()
        +getRide()
        +getFacility()
    }
    class Visitor {
        -int id
        -char* name
        -int age
        -float heightCm
        -int balance
        -bool canSwim
        -bool inQueue
        +isInQueue()
        +getCanSwim()
    }
    class Ride {
        -char* name
        -int capacity
        -Visitor** waitingVisitors
        -int waitingCount
        -int queueCapacity
        -RideRestriction** restrictions
        -int restrictionCount
        +canEnter()
        +operateRide()
        +getWaitingVisitor()
        +getRestriction()
        -expandQueue()
    }
    class RideRestriction {
        <<abstract>>
        +isSatisfiedBy()
        +getRestrictionType()
    }
    class AdultRestriction {
        -int minAge
        -float minHeightCm
    }
    class ChildRestriction {
        -int maxAge
        -float maxHeightCm
    }
    class WaterRestriction {
        +isSatisfiedBy()
    }
    class CommercialFacility {
        <<abstract>>
        -const Park& park
        -char* name
        #isRegisteredCustomer()
        +getFacilityType()
        +getItemCount()
        +getItemName()
        +getItemPrice()
        +isAvailable()
        +purchase()
    }
    class Restaurant {
        -char** menuItems
        -int* menuPrices
        -int menuSize
        #purchaseFood()
    }
    class GiftShop {
        -char** products
        -int* productPrices
        -int* stock
        -int productCount
        #purchaseProduct()
    }
    class CafeShop {
        -resolveItem()
        +getFacilityType()
        +getItemCount()
        +getItemName()
        +getItemPrice()
        +isAvailable()
        +purchase()
    }
    Park *-- "0..*" Visitor
    Park *-- "0..*" Ride
    Park *-- "0..*" CommercialFacility
    CommercialFacility <|-- Restaurant : virtual
    CommercialFacility <|-- GiftShop : virtual
    Restaurant <|-- CafeShop
    GiftShop <|-- CafeShop
    Ride *-- "0..*" RideRestriction
    Ride --> "0..*" Visitor : waiting visitors
    RideRestriction <|-- AdultRestriction
    RideRestriction <|-- ChildRestriction
    RideRestriction <|-- WaterRestriction
```

## Registration and ownership

- Park owns three independently growing arrays. Start with positive capacities and double each as needed. Ride names are unique among rides and facility names among facilities. Reject empty names, duplicate visitor IDs and facilities tied to another park.
- `Park::addVisitor` accepts registration data. The park creates one visitor with a private constructor and an immutable ID. Copying and assignment are deleted. Use the registered visitor ID for queue entries and the visitor returned by the park for purchases. Equality compares IDs, while registration checks the exact object address within this park.
- `Park::addRide(name, capacity)` creates an unrestricted ride. For a restricted ride, supply a dynamically allocated array of individually allocated rules and its count. On success the ride owns the original array and rules. The caller’s pointer becomes null. Failure or an exception leaves the pointer unchanged and cleanup with the caller.
- `Park::addFacility(CommercialFacility*& facility)` takes a named base pointer to a new, unowned Restaurant, GiftShop or CafeShop. The constructor copies the catalog input data. On success Park stores the same object and clears the supplied pointer. On rejection or exception the caller must release the object. Never pass a stack address or an alias of an already owned object.
- Search methods have const and mutable overloads. They return borrowed pointers or null. Never delete a search result. Indexed getters return read-only references. Check every index before access.
- Release facilities and rides before visitors. Park, Ride and Visitor cannot be copied. Commercial facilities cannot be copied. In the park destructor, delete each stored facility through its virtual base destructor and release the pointer array with `delete[]`. Both polymorphic bases have virtual destructors. Clean up partial allocations on failure and update counts only after successful insertion.

### Registering a facility

```cpp
bool addCafe(Park& park)
{
    const char* food[] = {"Tea"};
    const char* gifts[] = {"Mug"};
    int prices[] = {990}, giftPrices[] = {2500}, stock[] = {2};
    CommercialFacility* facility = new CafeShop(
        park, "Corner", food, prices, 1, gifts, giftPrices, stock, 1);
    try
    {
        if (park.addFacility(facility))
            return true;
    }
    catch (...)
    {
        delete facility;
        throw;
    }
    delete facility;
    return false;
}
```

### Registering a ride

Call `park.joinQueue(1, "Slide")` after registering visitor 1 and creating the slide. The example below illustrates ownership during ride creation. The empty initializer ensures that both pointers initially hold null, so a partially built array can be cleaned up safely.

```cpp
void releaseRules(RideRestriction** rules, int count)
{
    for (int i = 0; i < count; ++i)
        delete rules[i];
    delete[] rules;
}

bool addSlide(Park& park)
{
    RideRestriction** rules = new RideRestriction*[2]{};
    try
    {
        rules[0] = new AdultRestriction(16, 140);
        rules[1] = new WaterRestriction();
        if (park.addRide("Slide", 4, rules, 2))
            return true;
    }
    catch (...)
    {
        releaseRules(rules, 2);
        throw;
    }
    releaseRules(rules, 2);
    return false;
}
```

## Rides and eligibility

- The array must contain distinct, non-null pointers, each allocated with `new`. Supply its true length. Construct all rules before passing the array to the park. Park calls the private static Ride::validateRestrictions before construction. The ride finishes its own allocations before taking ownership. Its destructor must delete each owned rule through its virtual destructor, then release the array with `delete[]`. No restriction cloning is needed.
- Reject duplicate restriction types and the Adult + Child combination. Adult checks inclusive minimum age and height. Child checks inclusive maxima. Water has no data members and requires swimming ability. Water may accompany either age category. Every selected check must pass.
- `Park::joinQueue(visitorId, rideName)` looks up both objects within the same park. It returns false if either lookup fails or `Ride::canEnter` rejects the visitor. The ride checks the waiting flag and all its restrictions. It has no stored park reference. The private `Ride::operator+=` expands the queue if necessary, appends the registered visitor pointer and sets the flag. The menu cannot bypass the park's checks.
- `operateRide()` boards the earliest arrivals up to the positive cycle capacity, clears their flags, keeps the remaining order and returns the number boarded. An empty queue returns zero. A ride releases any remaining queue flags on destruction and deletes only its waiting array, never the visitors.
- Compare waiting counts using the two directions of `operator<`. If neither ride has fewer waiting visitors, report a tie.

## Purchases

Use the same catalog functions through a CommercialFacility pointer for every purchase. The menu can call `isAvailable` before offering a top-up. No type checks are needed to buy an item.

| Facility | Catalog and stock |
| --- | --- |
| Restaurant | Food is always available for a valid menu index. |
| GiftShop | Each product has a nonnegative stock count. Reduce it once after successful payment. |
| CafeShop | Show food first and merchandise second. For two foods, index 2 selects gift product 0. |

Restaurant and GiftShop virtually inherit CommercialFacility. CafeShop initializes the single shared base and rejects a combined count exceeding INT_MAX at construction. Its resolveItem helper checks the public index and calculates the parent-local index. The protected purchaseFood and purchaseProduct functions must use their own local arrays and counts, validate the customer and funds, and avoid calling virtual catalog functions with local indexes. All public catalog methods use the same combined order through either parent reference.

1. Use the facility's `const Park&` to verify that the customer's address matches the registered object. Two parks can register different people with the same ID.
2. Check index, availability and price. Parse amounts as whole agorot in the input layer. Reject negative amounts, invalid format and overflow. For example, ₪19.90 is 1990 agorot.
3. If funds are insufficient, the menu offers a positive top-up or cancellation. Recheck the balance after each deposit. Deposits already made remain on the account if the purchase is cancelled.
4. The facility rechecks registration, availability and funds before debiting. An unsuccessful purchase leaves stock and payment unchanged.

## Validation and error handling

- Keep input, output and recovery in the menu. The classes enforce the rules even when called directly. Use private setters during construction. Visitor validates a nonempty name, nonnegative age, positive finite height in centimetres and nonnegative integer balance. Ride validates a nonempty name and positive capacity. Copy names into owned buffers. No public method sets the ID, balance or queue flag directly.
- Both ride overloads use Park::registerRide. Only the two-argument addRide allows no rules. Its private Ride constructor delegates with (nullptr, 0). The restricted overload requires a nonempty array and its true count. Reject null entries, duplicate types on separate objects, repeated pointers and Adult with Child, in either order. The only valid pairs are Adult with Water and Child with Water.
- Return false for routine refusals such as duplicate registrations, invalid rule combinations, unknown queue targets, ineligible riders, insufficient purchase funds or unavailable merchandise. Reject null facility pointers and facilities registered to a different park. Never consume a caller's pointer on failure.
- Throw std::invalid_argument for invalid constructor data, negative amounts or a direct withdrawal exceeding the balance. A nonnegative affordability check returns false when funds are insufficient. Use std::overflow_error before a deposit would exceed INT_MAX and std::out_of_range for invalid item or collection indices. Handle exceptions in the menu. Release any resources still owned by the caller.
- CommercialFacility deletes its copy constructor and assignment operator. The compiler therefore disables copying and assignment for Restaurant, GiftShop and CafeShop. The base destructor remains virtual. Restaurant and GiftShop release their own arrays. CafeShop owns no additional storage.

## Building Part 1

The headers contain the declarations. Include each class header directly in files that use its members. Park.h and Ride.h use forward declarations. In particular, include Visitor.h before using a returned visitor's methods. Compile the menu to an object file without linking until Part 2 supplies the definitions. Keep the separate implementation notes out of the Part 1 submission.

## Part 1 work remaining

Complete the interactive `main.cpp` with input validation, display helpers and exception handling. Compile the actual submission without warnings or errors. Use raw arrays and pointers without STL containers or templates. Class implementations and linking are due in Part 2. The course PDF governs submission requirements.
