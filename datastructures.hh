// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <tuple>
#include <utility>
#include <limits>
#include <algorithm>
#include <functional>
#include <source_location>

// Omat includet
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <set>
#include <tuple>
#include <vector>
#include <cstddef>

// Types for IDs
using StopID = long int;
using RegionID = std::string;
using RouteID = std::string;
using Name = std::string;

// Return values for cases where required thing was not found
RouteID const NO_ROUTE = "!!NO_ROUTE!!";
StopID const NO_STOP = -1;
RegionID const NO_REGION = "!!NO_REGION!!";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "!!NO_NAME!!";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for a distance (in metres)
using Distance = int;

// Return value for cases where Distance is unknown
Distance const NO_DISTANCE = NO_VALUE;


// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

// ---------------------------------------------------------------------------------------
// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // Estimate of performance: O(1)
    // Short rationale for estimate:
    // because unordered_map keeps a stored amount of 
    // key-value pairs it holds internally, not on demand
    int stop_count();

    // Estimate of performance: O(n + r + z + c)
    // where n is the total number of stops, r is the total
    // number of regions, z is the total number of routes, and 
    // c is the total number of stop occurrences across all routes
    // Short rationale for estimate:
    // clearing stop storage and ordered indexes takes O(n)
    // clearing regions and their memberships takes O(n + r)
    // clearing routes and their outgoing connections takes
    // at most O(z + c) time
    void clear_all();

    // Estimate of performance: O(n)
    // Short rationale for estimate: 
    // capacity is reserved in advance and all n entries
    // of the hash table are visited once and each 
    // n stopID is copied into the result vector
    std::vector<StopID> all_stops();

    // Estimate of performance: O(log n) avg, amortized
    // Short rationale for estimate:
    // checking for an existing stopID and inserting into
    // an unordered_map take constant time on average
    // occasional rehashing costs in performance are amortized
    // over multiple insertions
    // now, inserting into the ordered sets takes O(log n) time,
    // and it dominates the time complexity overall:
    // O(1) + O(log n) = O(log n)
    bool add_stop(StopID id, Name const& name, Coord xy);

    // Estimate of performance: O(1) avg
    // Short rationale for estimate:
    // finding a stop by its ID in a hash table takes O(1)
    // time on average; the returned iterator allows us to
    // access the stop's name without extra lookup
    Name get_stop_name(StopID);

    // Estimate of performance: O(1) avg
    // Short rationale for estimate:
    // same rationale as previous - finding a stop by its ID
    // takes O(1) time on average, and the returned 
    // iterator allows to access the stop's coord
    // without extra lookup
    Coord get_stop_coord(StopID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(n)
    // Short rationale for estimate:
    // name_order- maintains pairs ordered by name, and each
    // stop ID is copied once into 'ids'
    std::vector<StopID> stops_alphabetically();

    // Estimate of performance: O(n)
    // Short rationale for estimate:
    // set is already ordered coordinate-wise, and each stop ID
    // is copied once into 'ids'
    std::vector<StopID> stops_coord_order();

    // Estimate of performance: O(log n + x) where x is the num of stops with the matching name
    // Short rationale for estimate:
    // thanks to lower_bound, while starts from the first matching name
    // in O(log n) time; then, only x matching stops are traversed
    std::vector<StopID> find_stops(Name const& name);

    // Estimate of performance: O(log n) avg
    // Short rationale for estimate:
    // the old name is removed and new entry is inserted into
    // the ordered set and both take O(log n)
    bool change_stop_name(StopID id, Name const& newname);

    // Estimate of performance: O(log n) avg
    // Short rationale for estimate:
    // the old coord arg is removed and new arg is inserted into
    // the ordered set and both take O(log n)
    bool change_stop_coord(StopID id, Coord newcoord);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(1) avg, amortized
    // Short rationale for estimate:
    // hash table lookup and insertion take O(1) avg with occasional
    // rehashing amortized throughout multiple insertions
    bool add_region(RegionID id, Name const& name);

    // Estimate of performance: O(1) avg
    // Short rationale for estimate:
    // this is a single hash table lookup that retrieves the region
    // by RegionID, so constant time complexity
    Name get_region_name(RegionID id);

    // Estimate of performance: O(r) where r is the num of regions 
    // Short rationale for estimate:
    // there are r RegionIDs and each is copied once into 'ids'
    std::vector<RegionID> all_regions();

    // Estimate of performance: O(1) avg, amortized
    // Short rationale for estimate:
    // stop lookup and region lookup both take O(1) avg;
    // inserting StopID into an unordered_set takes O(1) avg
    // amortized; and updating the stop's region ID takes O(1)
    bool add_stop_to_region(StopID id, RegionID parentid);

    // Estimate of performance: O(1) avg, amortized
    // Short rationale for estimate:
    // both region lookups take O(1) avg, and appending
    // a child ID to a vector is O(1) amortized operation.
    // updating the parent ID takes O(1)
    bool add_subregion_to_region(RegionID id, RegionID parentid);

    // Estimate of performance: O(p + 1) avg,
    // where p is the num of regions the stop belongs to
    // Short rationale for estimate:
    // finding the stop takes O(1) avg, and each of its p
    // ancestors is visited once using an O(1) hash table
    // lookup and an amortized O(1) vector insertion.
    std::vector<RegionID> stop_regions(StopID id);

    // B level tasks

    // Estimate of performance: O(n)
    // Short rationale for estimate:
    // each stop is visited once and its squared distance from
    // the relative origin is calculated in O(1) time.
    // since there are at most 6 elements in the vectors sorted
    // at a time, sorting also takes O(1) time relative to n
    // thus, each iteration takes constant time
    std::vector<StopID> stops_closest_to(StopID id);

    // Estimate of performance: O(log n + z + c) avg, amortized
    // where n is the total number of stops, z is the total number
    // of routes, and c is the total number of stop occurences across
    // all of the routes
    // Short rationale for estimate:
    // finding the stop and removing its belonging to 
    // a region take O(1) avg. removing entries from
    // the ordered sets takes O(log n)
    // all routes are traversed to check whether they contain
    // the stop, which takes O(z + c) 
    // removing old connections, erasing the stop, and restoring 
    // connections are linear, taking O(c) avg 
    // amortized time. 
    bool remove_stop(StopID id);

    // Estimate of performance: O(s + r + 1) avg where s is the number of stops
    // that either directly or indirectly belongs to the selected region
    // and r is the number of regions in the subtree including the 
    // selected region itself
    // Short rationale for estimate:
    // Depth-First search visits each region in the subtree once and 
    // examines stops that belong to it once. Hash table lookups are 
    // again O(1) avg and adding regions to the stack is an O(1) 
    // amortized time per region. updating the bounding box takes
    // O(1) per stop. Thus, r regions and s stops take O(s+ r) time
    std::pair<Coord, Coord> region_bounding_box(RegionID id);

    // Estimate of performance: O(h1 + h2 + 1) avg where 
    // h1 and h2 are the lengths of region hierarchies
    // Short rationale for estimate:
    // the ancestor hierarchies of the two stops are retrieved and
    // compared from up to down (the highest region and downwards)
    // each of the ancestors is examined at most a constant number of times.
    // '+ 1' accounts for the initial stop lookups even when both region
    // hierarchies are empty
    RegionID stops_common_region(StopID id1, StopID id2);

    // Estimate of performance: O(s + 1) avg, amortized
    // where s is the number of stops in the given route
    // Short rationale for estimate:
    // checking whether the route already exists takes O(1) avg and
    // each of the s stops is validated using an O(1) avg hash table
    // lookup. inserting a new route into the hash table takes O(1)
    // amortized time avg.
    // copying the vector of stop iDs takes O(s) time
    // adding s-1 consecutive stop connections takes O(s) avg amortized 
    // time because each connection requires two hash table accesses
    // and a vector insertion, with each taking O(1) avg amortized time
    bool add_route(RouteID id, std::vector<StopID> stops);

    // Estimate of performance: O(z)
    // where z is the number of route IDs
    // Short rationale for estimate:
    // each of the z route IDs is copied once into the result vector
    std::vector<RouteID> all_routes();

    // Estimate of performance: O(s + 1) avg
    // where s is the number of stops in the route being removed
    // Short rationale for estimate:
    // the route is found using a hash table lookup, then its stop
    // sequence is traversed to remove its outgoing connections
    // after that, the route is erased
    bool remove_route(RouteID id);

    // Estimate of performance: O(b + 1) avg
    // where b is the num of outgoing connections
    // Short rationale for estimate:
    // the stop and its adjacency entries are just hash table 
    // lookups, and each of the b outgoing connections is 
    // copied into 'result'
    std::vector<std::pair<RouteID, StopID>> routes_from(StopID stopid);

    // Estimate of performance: O(s + 1) avg
    // where s is the num of stop IDs in the route
    // Short rationale for estimate:
    // finding the route is an O(1) avg operation, but
    // returning its vector by value copies its s StopIDs
    // so it takes O(s) time
    std::vector<StopID> route_stops(RouteID id);

    // Estimate of performance: O(z + c)
    // where z is the total number of routes and c is
    // the total number of stop occurences across all the routes
    // Short rationale for estimate:
    // clearing routes_ removes all stored routes and their stop vectors
    // clearing outgoing_edges_ removes all associated adjacency entries
    // and connections, so both cleared in at most O(z+c) time
    void clear_routes();

    // Estimate of performance: O(n + e) avg, amortized
    // where n is the total number of stops and e is the total number
    // of directed connections between the stops
    // Short rationale for estimate:
    // I used BFS, and it discovers each stop at most once and examines
    // each outgoing connection at most once. checking whether a stop
    // has already been discovered is O(1) avg, and inserting into 
    // 'previous' takes O(1) avg amortized time. then, adding and removing
    // stops frm the queue is constant time operation. reconstructing the 
    // journey with build_journey() takes O(s) avg amortized time, where 
    // s refers to the number of stops in the resulting journey. s cannot
    // exceed n, so overall O(n + e)
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_any(StopID fromstop, StopID tostop);

//    // Non-compulsory operations

    // Estimate of performance: O(n + e) avg, amortized
    // where n is the total number of stops and e is the total number
    // of directed connections between the stops
    // Short rationale for estimate:
    // this function reuses journey_any(), in which BFS is implemented;
    // minimizing the number of edges also minimizes the number of stops
    // in the journey. its complexity is unchanged.
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_least_stops(StopID fromstop, StopID tostop);

    // Estimate of performance: O(n + e) avg, amortized
    // where n is the total number of stops and e is the total number
    // of directed connections between the stops
    // Short rationale for estimate:
    // DFS is designed to discover each stop at most once and examines 
    // each outgoing connection at most once. the frames keep track
    // of the current position in the outgoing connection of the current
    // position in the outgoing connections of each active stop. thus,
    // there is no need to examine the same conenctions again.
    // hash table lookups take O(1) avg, and insertions take O(1) avg
    // amortized time. adding frames to the stack takes O(1) amortized time,
    // and removing them takes O(1). reconstructing the cyclic requires
    // traversing the stack one time, which takes O(n) avg time.
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_with_cycle(StopID fromstop);

    // Estimate of performance: O((n+e) log n) avg, amortized,
    // where n is the total number of stops and e is the total number
    // of directed connections between the stops
    // Short rationale for estimate:
    // Dijkstra's algorithm finalizes each stop at most once and examines
    // each outgoing connection once at most. Hash table lookups take O(1)
    // on avg, and updating a candidate's distance requires 1) removing its
    // old entry and 2) inserting a new entry into the ordered set. Both are
    // O( log n). Journey reconstruction takes at most O(n) avg time.
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_shortest_distance(StopID fromstop, StopID tostop);

private:
    // Add stuff needed for your class implementation here
    // Explain below your rationale for choosing the data structures you use in
    // this class.

    // a hash table (undordered map) was chosen for storing stops because
    // multiple of the functions access stops by their unique IDs (for example,
    // get_stoop_coord, remove_stop, and change_stop_coord). it provides O(1)
    // lookup, insertion, and removal on average.

    // struct allows to group related properties into one object,
    // which in our case is stop. it allows us to store and access stops
    // via a single entry
    struct Stop {
        Name name;
        Coord coord;
        RegionID region = NO_REGION;
    };

    std::unordered_map<StopID, Stop> stops_;

    // a set keeps the stops ordered alphabetically, so there is
    // no need to sort them every time stops_alphabetically() is
    // called.
    // I did not use std::set<Name> name_order_ because there can 
    // be stops with the same name as long as their IDs are different
    std::set<std::pair<Name, StopID>> name_order_;

    // a set keeps the stops ordered by their squared distance from
    // (0, 0), and the tiebreaker is y-coordinate if the 
    // distances are equal.
    // stop ID to prevent stops with the same distance and y-coord
    // to not be treated as duplicates.
    // long long is used instead of ints to avoid int overflow.
    std::set<std::tuple<long long, int, StopID>> coord_order_;

    // this function constructs a tuple needed as argument for 
    // coord_order_. it saves some space in the code when
    // calculating the squared distances
    std::tuple<long long, int, StopID> coord_arg(StopID id, Coord xy);

    // unordered set for stops because it prevents duplicate stopIDs
    // and provides avg O(1) insertion, removal, and membership checks
    // also, the iteration order is not important for the functions
    // trade-off compared with vector is more memory overhead

    // vector for subregions because it allows for efficient appending
    // and simple iteration over the children while having low memory
    // overhead and good performance for iterations. 
    // the order of the children is not important and there is no need
    // for fast individual lookups or removals
    // though, checking a child existence requires a linear search
    struct Region {
        Name name;
        RegionID parent = NO_REGION;
        std::unordered_set<StopID> stops;
        std::vector<RegionID> subregions;
    };

    // unordered map because it provides on avg O(1) lookup, insertion, 
    // and deletion by regionID. each region stores its parent ID and
    // immediate child regions' IDs for both upward and downward traversal
    // due to hash collisions, the worst case can be linear for lookups
    std::unordered_map<RegionID, Region> regions_;

    // unordered map because hash map allows O(1) avg access to routes by ID;
    // vector was chosen over other data structures because it preserves the 
    // travel order of stops and allows efficient sequential traversal
    std::unordered_map<RouteID, std::vector<StopID>> routes_;

    // this data structure is an adjacency list that represents the directed graph
    // of stops and routes. there is a nested structure, with an unordered_map on the
    // outside and inside. the outer unordered_map provides O(1) avg access to the
    // outgoing connections of a given stop; the inner unordered_map groups these 
    // connections by their route ID. this allows efficient removal of connections
    // that belong to a specific route without examining connections of unrelated
    // routes. as for the vector, it is used for the destination stops because the same
    // route can visit a stop multiple times and have different next stops. thanks to
    // this structure, DFS, BFS, and Dijkstra's algorithm can access the neighboring
    // stops without scanning all routes.
    std::unordered_map<StopID, std::unordered_map<RouteID, std::vector<StopID>>> outgoing_edges_;

    // this helper function is needed to create directed edges between
    // consecutive stops of a given route and stores them outgoing_edges_
    // it will be used when adding a route OR rebuilding its connections as
    // a stop is removed
    void add_route_connections(const RouteID& id, const std::vector<StopID>& stops);

    // this helper function does the opposite, removing outgoing edges
    // associated with a given route. it will also not affect connections
    // that belong to other routes. it will be used when removing a route
    // or before modifying its stop sequence
    void remove_route_connections(const RouteID& id, const std::vector<StopID>& stops);

    // helper function to calculate distance from one point to another
    Distance distance_between_stops(StopID from, StopID to);

    // this helper function is for reconstructing a journey after a graph search
    // during the search, the hash table 'previous' keeps track of each
    // discovered stop, the stop frm which it was reeached, and the route
    // used to reach it. it also allows the search algorithm to efficiently
    // check whether a stop has already been discovered.
    // the predecessor info points toward the starting stop, so the journey
    // is reconstructed backwards from the destination and then finally reversed
    // the complexity of this function is just O(s) avg where s is the number of stops
    // in the resulting journey. that's because following predecessor is O(s) avg,
    // reversing path vector is O(s), constructing journey tuples is O(s), and 
    // calculating distances is O(s).
    std::vector<std::tuple<StopID, RouteID, Distance>> build_journey(
        StopID from,
        StopID to,
        const std::unordered_map<StopID, std::pair<StopID, RouteID>>& previous
    );
};

#endif // DATASTRUCTURES_HH
