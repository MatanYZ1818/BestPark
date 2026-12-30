# BestPark

BestPark is a C++ console application for theme park staff. Staff register visitors, configure rides, manage queues and sell food and merchandise using each visitor’s prepaid balance.

The [interactive menu](main.cpp) provides eight operations. The 11 class headers define the interfaces for visitors, rides, restrictions and commercial facilities.

## Main menu

Enter one number per line. Names can contain spaces. Enter heights in whole centimetres. Balances, prices and top-ups use whole shekels (`int`). Enter `20` for ₪20.

| Key | Action | What happens |
|---|---|---|
| 1 | Register a visitor | Enter a name, age, height, swimming ability and starting balance. The menu displays the generated ID. |
| 2 | Add a ride | Enter a unique ride name, seats per cycle and any combination of the three restrictions. |
| 3 | Add a commercial facility | Choose Restaurant, GiftShop or CafeShop and enter the relevant catalog entries. |
| 4 | Operate a ride | Board visitors in arrival order up to capacity. Show how many boarded and how many remain. |
| 5 | Join a queue | Enter a visitor ID and ride name. The visitor must meet every restriction and be outside all queues. |
| 6 | Compare rides | Select two different rides. Show the shorter queue or report a tie. |
| 7 | Make a purchase | Select a visitor, facility and item. If funds are insufficient, offer a top-up or cancellation. |
| 8 | Display park information | Browse visitors, rides, queues or facilities. Enter `0` to return to the main menu. |
| 0 | Exit | End the session and release park resources. |

## Ride restrictions and queues

**A ride can use Adult and Child together.** The class names describe independent checks. Adult sets a minimum height and Child sets a maximum age. Water can accompany either or both.

| Restriction | Required condition | Example |
|---|---|---|
| [AdultRestriction](AdultRestriction.h) | `visitor.getHeightCm() >= minHeightCm` | At least 130 cm tall |
| [ChildRestriction](ChildRestriction.h) | `visitor.getAge() <= maxAge` | At most 12 years old |
| [WaterRestriction](WaterRestriction.h) | `visitor.getCanSwim()` | Can swim |

A ride starts with no rules. Add each rule through `Ride::addRestriction`. All eight combinations are valid, including no rules and all three rules. Reject a second rule of the same type. Every selected check must pass.

For a slide with **all three** example rules, a 12-year-old swimmer who is exactly 130 cm tall qualifies. A 13-year-old swimmer of the same height fails the age check. A 12-year-old non-swimmer of the same height fails the swimming check.

1. `Park::joinQueue` finds the visitor by ID and the ride by name in the same park.
2. `Ride::canEnter` checks the visitor’s queue flag and all active restrictions. A visitor can wait in only one queue.
3. After approval, `Park` calls the private `Ride::operator+=` to append the visitor pointer and set the queue flag.
4. `operateRide()` boards the earliest arrivals, clears their flags and preserves the remaining order. It returns the number boarded, or zero for an empty queue.

Seat capacity limits one cycle. The waiting queue can grow beyond that capacity.

## Classes and responsibilities

| Class | Responsibility |
|---|---|
| [Park](Park.h) | Own registered objects, perform lookups and coordinate queue entry. |
| [Visitor](Visitor.h) | Store identity, eligibility data, balance and queue membership. |
| [Ride](Ride.h) | Own restrictions, check eligibility and operate a FIFO queue. |
| [RideRestriction](RideRestriction.h) | Define the abstract interface for the three eligibility checks listed above. |
| [CommercialFacility](CommercialFacility.h) | Define the shared catalog and purchase interface and verify customers against the park. |
| [Restaurant](Restaurant.h) | Manage menu items and prices. |
| [GiftShop](GiftShop.h) | Manage products, prices and stock. |
| [CafeShop](CafeShop.h) | Combine both catalogs and route purchases to the correct parent. |

## Class diagram

The park owns the registered visitors, rides and commercial facilities. Each facility keeps a non-owning `const Park&` reference to check customer registration. The linked headers contain the full declarations.

```mermaid
classDiagram
    direction TB
    class Park {
        -char* parkName
        -Visitor** visitors
        -Ride** rides
        -CommercialFacility** facilities
        +addVisitor()
        +addRide()
        +addFacility()
        +findVisitorById()
        +findRideByName()
        +findFacilityByName()
        +isRegistered()
        +joinQueue()
    }
    class Visitor {
        -int nextId$
        -const int id
        -char* name
        -int age
        -int heightCm
        -int balance
        -bool canSwim
        -bool inQueue
        +getId()
        +getBalance()
        +isInQueue()
    }
    class Ride {
        -char* name
        -int capacity
        -Visitor** waitingVisitors
        -int waitingCount
        -int queueCapacity
        -RideRestriction* restrictions[3]
        -int restrictionCount
        +addRestriction()
        +canEnter()
        +operateRide()
        -expandQueue()
    }
    class RideRestriction {
        <<abstract>>
        +isSatisfiedBy()
        +getRestrictionType()
    }
    class AdultRestriction {
        -int minHeightCm
    }
    class ChildRestriction {
        -int maxAge
    }
    class WaterRestriction {
        +isSatisfiedBy()
    }
    class CommercialFacility {
        <<abstract>>
        -char* name
        -const Park& park
        #isRegisteredCustomer()
        +hasCompleteCatalog()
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
        +addMenuItem()
        #purchaseFood()
    }
    class GiftShop {
        -char** products
        -int* productPrices
        -int* stock
        -int productCount
        +addProduct()
        #purchaseProduct()
    }
    class CafeShop {
        -resolveItem()
        +hasCompleteCatalog()
        +getItemCount()
        +purchase()
    }
    Park *-- "0..*" Visitor
    Park *-- "0..*" Ride
    Park "1" *-- "0..*" CommercialFacility
    Ride --> "0..*" Visitor : waiting visitors
    Ride *-- "0..3" RideRestriction
    RideRestriction <|-- AdultRestriction
    RideRestriction <|-- ChildRestriction
    RideRestriction <|-- WaterRestriction
    CommercialFacility <|-- Restaurant : virtual
    CommercialFacility <|-- GiftShop : virtual
    Restaurant <|-- CafeShop
    GiftShop <|-- CafeShop
```

## Registration and memory ownership

`Visitor` assigns each visitor an immutable ID using the shared `static int nextId`. The menu uses the generated ID for queues and purchases. `operator==` compares IDs, while `Park::isRegistered` verifies that the exact visitor object belongs to this park.

| Owner | Resources to release |
|---|---|
| `Park` | Park name, registered visitors, rides and facilities, and their three independently growing pointer arrays |
| `Visitor` | Visitor name |
| `Ride` | Ride name, waiting pointer array and each accepted restriction object |
| `CommercialFacility` | Facility name |
| `Restaurant` | Copied food names, menu array and prices |
| `GiftShop` | Copied product names, product array, prices and stock |
| `CafeShop` | The parent destructors release both catalogs and the shared virtual base. |

The menu passes newly allocated, unowned objects by reference to `Park::addVisitor(Visitor&)`, `Park::addRide(Ride&)`, `Park::addFacility(CommercialFacility&)` and `Ride::addRestriction(RideRestriction&)`.

- On success, the receiver owns the object. On rejection or exception, the caller must release it. Never register a stack object or pass an already owned object for a second transfer.
- Search results are borrowed pointers or `nullptr`. Indexed getters return read-only references. Growing a pointer array must preserve the addresses of its objects.
- Destroy facilities and rides before visitors. A ride clears the flags of anyone still waiting and releases its queue array. The park owns the visitors.
- Delete each owned restriction through its virtual destructor. Each `Ride` stores its three pointer slots directly, so **never call `delete[]` on `restrictions`**.
- Copying and assignment are disabled for parks, rides, visitors and commercial facilities. Both polymorphic bases have virtual destructors.

## Catalogs and purchases

Construct each facility with its park and name, then populate it before registration. `Park::addFacility` should reject a duplicate facility name, a different park or an incomplete catalog.

| Facility | How to populate it | Availability |
|---|---|---|
| Restaurant | Call `addMenuItem(name, price)` at least once. | Every valid food item is available. |
| GiftShop | Call `addProduct(name, price, quantity)` at least once. | A product needs positive stock. |
| CafeShop | Use both inherited methods. `hasCompleteCatalog()` requires both categories. | Apply the rule for the selected category. |

`Restaurant` and `GiftShop` virtually inherit `CommercialFacility`. The `CafeShop` constructor initializes their one shared base. Copy each item name when adding it because the menu reuses its input buffer.

**Catalog indexing.** The menu starts numbering at 1 and converts the selection to a zero-based index. A CafeShop lists food first. With two foods, menu selection 3 becomes catalog index 2. `resolveItem` maps that to product index 0. Inside `purchaseFood` and `purchaseProduct`, use the parent’s local arrays and counts so that a local index is never interpreted as a combined index again.

**Payment.** Check availability before offering a top-up. Recheck the balance after every deposit. Entering `0` cancels the purchase and leaves earlier deposits in the account. At purchase time, verify registration, stock and funds again. Debit once and reduce merchandise stock once on success. A failed purchase leaves payment and stock unchanged.

## Operators

The headers declare nine overloads across six distinct operator symbols, excluding assignment.

| Expression | Meaning |
|---|---|
| `visitor += amount` | Deposit funds. |
| `visitor -= amount` | Withdraw funds. |
| `visitor >= amount` | Check affordability. |
| `firstVisitor == secondVisitor` | Compare visitor IDs. |
| `firstRide < secondRide` | Compare waiting counts. If neither direction is true, the queues are equal. |
| `ride += visitor` | Append an eligible visitor. The park calls this private operator after checking eligibility. |
| `os << visitor` | Print visitor details. |
| `os << ride` | Print ride details and restrictions. |
| `os << facility` | Print the catalog through the virtual facility interface. |

## Validation and error handling

The menu handles prompts, input format and recovery. Constructors and methods must also enforce their rules when called directly.

| Situation | Expected behavior |
|---|---|
| Blank name, negative age, nonpositive height or seat count, negative price, stock or balance | Throw `std::invalid_argument`. |
| Negative transaction amount or direct withdrawal exceeding the balance | Throw `std::invalid_argument`. |
| Deposit exceeding `INT_MAX` | Throw `std::overflow_error` before changing the balance. |
| Invalid collection or catalog index | Throw `std::out_of_range`. |
| Duplicate rule type, rejected registration, unknown queue target, ineligible rider or declined purchase | Return `false` without changing ownership or charging the visitor. |
| Allocation failure | Clean up partial allocations and propagate the exception. Update counts only after insertion succeeds. |
