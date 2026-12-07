// Datastructures.cc

#include <cstdlib>
#include <cassert>
#include <utility>

#include "datastructures.hh"

#include <random>

#include <cmath>
#include <queue>

std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

// Modify the code below to implement the functionality of the class.
// Also remove comments from the parameter names when you implement
// an operation (Commenting out parameter name prevents compiler from
// warning about unused parameters on operations you haven't yet implemented.)

Datastructures::Datastructures()
{

}

Datastructures::~Datastructures()
{

}

int Datastructures::stop_count()
{
    // replace with your implementation
    return static_cast<int>(stops_.size());
}

void Datastructures::clear_all()
{
    // replace with your implementation
    stops_.clear();
    name_order_.clear();
    coord_order_.clear();
    regions_.clear();
    routes_.clear();
    outgoing_edges_.clear();
}

std::vector<StopID> Datastructures::all_stops()
{
    // replace with your implementation

    std::vector<StopID> ids;
    // since we already know exactly how many IDs there are,
    // we can allocate sufficient capacity immediately
    ids.reserve(stops_.size());

    for (const auto& i : stops_) {
        ids.push_back(i.first);
    }

    return ids;
    
}

bool Datastructures::add_stop(StopID id, const Name& name, Coord xy)
{
    // replace with your implementation
    
    if  (stops_.find(id) != stops_.end()) {
        return false;
    }

    stops_[id] = Stop{name, xy};
    name_order_.insert({name, id});
    coord_order_.insert(coord_arg(id, xy));

    return true;
}

Name Datastructures::get_stop_name(StopID id)
{
    // replace with your implementation
    auto it = stops_.find(id);

    if (it == stops_.end()) {
        return NO_NAME;
    }

    // Stop object is accessed and its name is returned
    return it -> second.name;
}

Coord Datastructures::get_stop_coord(StopID id)
{
    // replace with your implementation
    auto it = stops_.find(id);

    if (it == stops_.end()) {
        return NO_COORD;
    }

    // Stop object is accessed and its coord is returned
    return it->second.coord;
}

std::vector<StopID> Datastructures::stops_alphabetically()
{
    // replace with your implementation

    // the function is very similar to all_stops(),
    // but here I used a set instead of an unordered map
    std::vector<StopID> ids;
    ids.reserve(name_order_.size());

    for (const auto& i : name_order_) {
        ids.push_back(i.second);
    }

    return ids;
}

std::tuple<long long, int, StopID>Datastructures::coord_arg(StopID id, Coord xy) {
    long long x = xy.x;
    long long y = xy.y;

    long long d_squared = x*x + y*y;

    return {d_squared, xy.y, id};
}

std::vector<StopID> Datastructures::stops_coord_order()
{
    // replace with your implementation
    std::vector<StopID> ids;
    ids.reserve(coord_order_.size());

    for (const auto& i : coord_order_) {
        ids.push_back(std::get<2>(i));
    }

    return ids;
}

std::vector<StopID> Datastructures::find_stops(Name const& name)
{
    // replace with your implementation
    std::vector<StopID> ids;

    // I used lower bound to avoid scanning through all elements, as
    // the set is ordered, so it is possible to find the starting position
    // in log time (instead of n) and iterate only through items that have 
    // the matching name
    auto it = name_order_.lower_bound({name, std::numeric_limits<StopID>::lowest()});
    
    while (it != name_order_.end() && it->first == name) {
        ids.push_back(it->second);
        ++it;
    }

    return ids;
}

bool Datastructures::change_stop_name(StopID id, const Name& newname)
{
    // replace with your implementation
    auto it = stops_.find(id);

    if (it == stops_.end()) {
        return false;
    }

    if (it->second.name == newname) {
        return true;
    }

    // that is to ensure proper alphabetical order with the new name
    name_order_.erase({it->second.name, id});

    it->second.name = newname;
    name_order_.insert({newname, id});

    return true;
}

bool Datastructures::change_stop_coord(StopID id, Coord newcoord)
{
    // replace with your implementation
    // the function in principle is very similar to change_stop_name()

    auto it = stops_.find(id);

    if (it == stops_.end()) {
        return false;
    }

    if (it->second.coord == newcoord) {
        return true;
    }

    coord_order_.erase(coord_arg(id, it->second.coord));

    it->second.coord = newcoord;
    coord_order_.insert(coord_arg(id, newcoord));

    return true;
}

bool Datastructures::add_region(RegionID id, const Name& name)
{
    // replace with your implementation
    // similar function to add_stop: if ID already exists, false returned;
    // if not, then region is initialized
    if (regions_.find(id) != regions_.end()) {
        return false;
    }

    regions_[id] = Region{name, NO_REGION, {}, {}};

    return true;
}

Name Datastructures::get_region_name(RegionID id)
{
    // replace with your implementation
    // similar function to get_stop_name()
    auto it = regions_.find(id);

    if (it == regions_.end()) {
        return NO_NAME;
    }

    return it->second.name;
}

std::vector<RegionID> Datastructures::all_regions()
{
    // replace with your implementation
    // the implementation is similar to all_stops() function
    std::vector<RegionID> ids;
    ids.reserve(regions_.size());

    for (const auto& i : regions_) {
        ids.push_back(i.first);
    }

    return ids;
}

bool Datastructures::add_stop_to_region(StopID id, RegionID parentid)
{
    // replace with your implementation
    // 

    auto it = stops_.find(id);

    // if stop is not found
    if (it == stops_.end()) {
        return false;
    }

    // if this stop already belongs to a region
    if (it->second.region != NO_REGION) {
        return false;
    }

    auto region_it = regions_.find(parentid);

    // if region is not found
    if (region_it == regions_.end()) {
        return false;
    }

    // id is inserted into the region's collection of stops
    region_it->second.stops.insert(id);

    // setting stop's region to parentid, making both sides consistent
    it->second.region = parentid;

    return true;
}

bool Datastructures::add_subregion_to_region(RegionID id, RegionID parentid)
{
    // replace with your implementation
    // the function in principle is very similar to the
    // previous one
    auto child_it = regions_.find(id);

    // subregion is not found
    if (child_it == regions_.end()) {
        return false;
    }

    // subregion already has its parent region
    if (child_it->second.parent != NO_REGION) {
        return false;
    }

    auto parent_it = regions_.find(parentid);

    // region is not found
    if (parent_it == regions_.end()) {
        return false;
    }

    // the subregion is added into region's collection of subregions
    parent_it ->second.subregions.push_back(id);
    // the subregion has its parent region assigned
    child_it->second.parent = parentid;
    return true;
}

std::vector<RegionID> Datastructures::stop_regions(StopID id)
{
    // replace with your implementation
    // so if a stop belongs to multiple nested regions, then IDs are returned
    // from the lowest to the highest. if it doesn't belong to a region, empty
    // vector is returned; if stop not found, {NO_REGION} is returned 
    // i.e. the traversal direction is upwards

    std::vector<RegionID> regions;

    auto it = stops_.find(id);

    if (it == stops_.end()) {
        return {NO_REGION};
    }

    RegionID current_region = it->second.region;
    while (current_region != NO_REGION) {
        regions.push_back(current_region);
        auto region_it = regions_.find(current_region);
        current_region = region_it->second.parent;
    }
    
    return regions;
}

// B level 

std::vector<StopID> Datastructures::stops_closest_to(StopID id)
{
    // replace with your implementation
    // my approach here is to have a sorted vector with at most
    // 6 stops at a time and reject the distance if it's larger
    // than each distance currently in the vector
    // if no stop, return {NO_STOP}
    auto it = stops_.find(id);

    if (it == stops_.end()) {
        return {NO_STOP};
    }

    // selected stop's coords are the relative origin
    Coord relative_origin = it->second.coord;

    // this is similar to my coord_arg() function
    std::vector<std::tuple<long long, int, StopID>> closest_stops;
    closest_stops.reserve(6);

    // iterating through all stops in the hash table
    for (const auto& i : stops_) {
        // skip the reference stop
        if (i.first == id) {
            continue;
        }
        Coord xy = i.second.coord;

        long long distance_x = static_cast <long long>(xy.x) - relative_origin.x;
        long long distance_y = static_cast<long long>(xy.y) - relative_origin.y;

        // taking the square root in the distance is unnecessary, since it does
        // not change the relative ordering of distances
        long long distance_squared = distance_x*distance_x + distance_y*distance_y;

        std::tuple<long long, int, StopID> candidate_stop = {distance_squared, xy.y, i.first};

        // if there are already 5 stops and the candidate is worse than the last
        // candidate based on distance, y-coord, and ID, then skip it
        if (closest_stops.size() == 5 && candidate_stop >= closest_stops.back()) {
            continue;
        }

        // insert the candidate into the vector
        closest_stops.push_back(candidate_stop);

        // to restore order, sort is needed
        std::sort(closest_stops.begin(), closest_stops.end());

        // the last one (the furthest) removed if the num of stops is 6
        if (closest_stops.size() > 5) {
            closest_stops.pop_back();
        }
    }

    std::vector<StopID> result;
    
    for (const auto& i : closest_stops) {
        result.push_back(std::get<2>(i));
    }

    return result;

}

bool Datastructures::remove_stop(StopID id)
{
    // replace with your implementation
    auto it = stops_.find(id);

    if (it == stops_.end()) {
        return false;
    }

    const Stop& stop = it->second;

    // removing from ordered entries so the id of
    // a nonexistent stop does not appear when sorting
    name_order_.erase({stop.name, id});
    coord_order_.erase(coord_arg(id, stop.coord));

    // removing stop's belonging to a region
    if (stop.region != NO_REGION) {
        auto region_it = regions_.find(stop.region);
        region_it->second.stops.erase(id);
    }

    for (auto & i : routes_) {
        auto& route = i.second;
        
        // skipping the routes that don't contain the stop that is removed
        if (std::find(route.begin(), route.end(), id) == route.end()) {
            continue;
        }

        // removing old connections
        remove_route_connections(i.first, route);
        
        std::erase(route, id);
        
        // restoring connections 
        add_route_connections(i.first, route);
    }

    stops_.erase(it);

    return true;
}

std::pair<Coord,Coord> Datastructures::region_bounding_box(RegionID id)
{
    // replace with your implementation
    // as DFS visits each stop, smallest x and y coordinates as well as
    // largest x and y coordinates are updated, with the first stop
    // initializing these values, and every additional stop expanding this
    // box 
    if (regions_.find(id) == regions_.end()) {
        return {NO_COORD, NO_COORD};
    } 

    // stack is initialized
    std::vector<RegionID> stack;
    stack.push_back(id);

    // bounding box is initialized
    Coord lower_left = NO_COORD;
    Coord upper_right = NO_COORD;

    bool found_stop = false;

    // DFS traversal, as long as there are regions to process,
    // it continues
    while (!stack.empty()) {
        // since DFS uses stack, it works with LIFO principle
        RegionID current_region = stack.back();
        stack.pop_back();

        auto region_it = regions_.find(current_region);

        // using reference and const avoids copying and modifying
        const Region& region = region_it->second;

        // examining the region's stops
        for (StopID i : region.stops) {
            auto it = stops_.find(i);

            const Coord& xy = it->second.coord;

            // handling of the first stop
            if (!found_stop) {
                lower_left = xy;
                upper_right = xy;
                found_stop = true;
            }
            // expanding the bounding box gradually
            else {
                lower_left.x = std::min(lower_left.x, xy.x);
                lower_left.y = std::min(lower_left.y, xy.y);
                upper_right.x = std::max(upper_right.x, xy.x);
                upper_right.y = std::max(upper_right.y, xy.y);
            }
        }
        // by discovering child regions, we can examine stops
        // that belong indirectly
        for (const RegionID& child : region.subregions) {
            stack.push_back(child);
        }
    }
    return {lower_left, upper_right};

}

RegionID Datastructures::stops_common_region(StopID id1, StopID id2)
{
    // replace with your implementation
    // lowest common ancestor problem
    // using the function stop_region() I've implemented, I
    // can check the common ancestor of the two stops by
    // comparing their stop_regions() result from the back

    std::vector<RegionID> first_region = stop_regions(id1);
    std::vector<RegionID> second_region = stop_regions(id2);

    // init, and if nonexistent stop, then NO_REGION is returned
    RegionID common_region = NO_REGION;

    while (!first_region.empty() && !second_region.empty()) {
        if (first_region.back() != second_region.back()) {
            break;
        }

        common_region = first_region.back();

        // remove that current common region from the vector
        // to check if there is a more 'local' ancestor
        first_region.pop_back();
        second_region.pop_back();
    }

    return common_region;
    
}


bool Datastructures::add_route(RouteID id, std::vector<StopID> stops)
{
    // replace with your implementation
    if (routes_.find(id) != routes_.end()) {
        return false;
    }

    // the operation must fail if only one stop is supplied
    // or if there is an empty route
    if (stops.size() < 2) {
        return false;
    }

    // if any of the stops does not exist, operation fails
    for (StopID stop : stops) {
        if(stops_.find(stop) == stops_.end()) {
            return false;
        }
    }
    
    routes_[id] = stops;

    add_route_connections(id, stops);

    return true;
}

std::vector<RouteID> Datastructures::all_routes()
{
    // replace with your implementation
    std::vector<RouteID> ids;
    ids.reserve(routes_.size());

    // going thorugh all the routes
    for (const auto& i: routes_) {
        ids.push_back(i.first);
    }

    return ids;
}

// my helper functions to add and remove route connections

void Datastructures::add_route_connections(const RouteID& id, const std::vector<StopID>& stops) {
    // iterating over each pair of consecutive stops
    for (std::size_t i = 0; i+1 < stops.size(); ++i) {
        // identifying the starting and destination stops of the edge
        StopID from = stops[i];
        StopID to = stops[i+1];

        // adding a directed edge from "from" to "to" 
        outgoing_edges_[from][id].push_back(to);
    }
}

void Datastructures::remove_route_connections(const RouteID& id, const std::vector<StopID>& stops) {
    // iterating over the starting stops of all edges in the route
    for (std::size_t i = 0; i+1 < stops.size(); ++i) {
        auto it = outgoing_edges_.find(stops[i]);
        
        // stop is skipped if no outgoing connections
        if (it == outgoing_edges_.end()) {
            continue;
        }

        // all connections are removed from this stop belonging to the given route
        it ->second.erase(id);

        // if no outgoing connections remain, remove adjacency entry
        if (it->second.empty()) {
            outgoing_edges_.erase(it);
        }
    }
}


bool Datastructures::remove_route(RouteID id)
{
    // replace with your implementation
    // according to the task, false should be returned if no route exists
    // and otherwise the route is removed and true is returned
    
    auto it = routes_.find(id);

    if (it == routes_.end()) {
        return false;
    }

    // here I use my helper function that removes all edges
    // belonging to the route from the adjacency structure
    remove_route_connections(id, it->second);

    // route itself is removed
    routes_.erase(it);

    return true;

}

std::vector<std::pair<RouteID, StopID>> Datastructures::routes_from(StopID stopid)
{
    // replace with your implementation
    auto it = outgoing_edges_.find(stopid);
    std::vector<std::pair<RouteID, StopID>> result;

    if (stops_.find(stopid) == stops_.end()) {
        return {{NO_ROUTE, NO_STOP}};
    }

    // in case the stop exists but with no departing routes
    if (it == outgoing_edges_.end()) {
        return result;
    }

    // traversing the nested structure where the outer loop 
    // iterates over the routes that depart from the given stop,
    // and the inner loop iterates over the possible next stops
    // on the routes
    for (const auto& route : it->second) {
        for (StopID next : route.second)  {
            result.push_back({route.first, next});
        }
    }
    return result;

}

std::vector<StopID> Datastructures::route_stops(RouteID id)
{
    // replace with your implementation
    // a getter function for stops of a route
    // if not route, then return {NO_STOP}
    auto it = routes_.find(id);

    if (it == routes_.end()) {
        return {NO_STOP};
    }

    return it->second;

}

void Datastructures::clear_routes()
{
    // replace with your implementation
    // clearing routes means removing all routes and
    // journey connections, but we should preserve 
    // the stops and regions 

    routes_.clear();
    outgoing_edges_.clear();
    
}

Distance Datastructures::distance_between_stops(StopID from, StopID to) {
    const Coord& a = stops_.find(from)->second.coord;
    const Coord& b = stops_.find(to)->second.coord;

    long double diff_x = static_cast<long double>(b.x) - a.x;
    long double diff_y = static_cast<long double>(b.y) - a.y;

    // Pythagorean theorem; the result is rounded down
    return static_cast<Distance>(std::sqrt(diff_x*diff_x + diff_y*diff_y));
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::build_journey(
    StopID from,
    StopID to,
    const std::unordered_map<StopID, std::pair<StopID, RouteID>>& previous) { 
    
    std::vector<StopID> path;

    // journey reconstruction starts from the destination
    StopID current = to;

    // the predecessors are followed backwards until the 
    // starting stop is reached
    while (current != from) {
        path.push_back(current);

        // retrieving the stop frm which the current stop was reached
        auto it = previous.find(current);
        current = it->second.first;
    }

    // starting stop is included in the path
    path.push_back(from);

    // reversing the path 
    std::reverse(path.begin(), path.end());

    // preparing the vector of tuples
    std::vector<std::tuple<StopID, RouteID, Distance>> result;
    result.reserve(path.size());

    // init. cumulative distance from the starting stop
    Distance total_distance = 0;

    for (std::size_t i = 0; i < path.size(); ++i) {
        // at final stop, no departing route
        RouteID route = NO_ROUTE;

        // retrieve the route used to reach the next stop.
        if (i+1 < path.size()) {
            auto it = previous.find(path[i+1]);
            route = it->second.second;
        }

        // store the current stop, its outgoing route, and
        // the cumulative distance traveled
        result.push_back({path[i], route, total_distance});

        // adding the distance to the next stop before the 
        // next iteration
        if (i+1 < path.size()) {
            total_distance += distance_between_stops(path[i], path[i+1]);
        }
    }
    return result;

}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_any(StopID fromstop, StopID tostop)
{
    // replace with your implementation
    // I am going to use BFS here because it finds a
    // journey with the fewest stops, and this can be
    // reused in the next function.

    if (stops_.find(fromstop) == stops_.end() || stops_.find(tostop) == stops_.end()) {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }

    // queue of discovered stops whose outgoing connections 
    // haven't been explored 
    std::queue<StopID> queue;

    // stores discovered stops, its predecessor, and the route
    // that it took to reach this point. also used to check
    // whether a stop has already been discovered
    std::unordered_map<StopID, std::pair<StopID, RouteID>> previous;

    // BFS 
    
    // the starting point is marked as discovered, points
    // to itself because it has no predeccessor
    previous[fromstop] = {fromstop, NO_ROUTE};
    queue.push(fromstop);

    while (!queue.empty()) {
        StopID current = queue.front();
        queue.pop();

        // if the destination is reached, the journey is 
        // reconstructed with the predecessor information
        // collected during the search
        if (current == tostop) {
            return build_journey(fromstop, tostop, previous);
        }

        // finding all the outgoing connections of the 
        // current stop
        auto it = outgoing_edges_.find(current);

        // next stop in the queue if there are no outgoing
        // connections
        if (it == outgoing_edges_.end()) {
            continue;
        }

        // iter. over all routes that depart from the 
        // current stop
        for (const auto& route : it->second) {
            // iter over the next stops reachable immediately
            // from this route
            for (StopID next : route.second) {
                // ONLY consider stops that haven't
                // been discovered
                if (previous.find(next) == previous.end()) {

                    // predecessor and route taken to reach the
                    // newly discovered stop is recorded
                    previous[next] = {current, route.first};
                    queue.push(next);
                }
            }
        }
    }
    
    // {} because if te queue becomes empty without
    // reaching destination, no journey exists between
    // 'fromstop' to 'tostop'
    return {};
}

// C level tasks

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_least_stops(StopID fromstop, StopID tostop)
{
    // replace with your implementation
    // BFS reused
    return journey_any(fromstop, tostop);
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_with_cycle(StopID fromstop)
{
    // replace with your implementation
    // DFS algorithm to find a cycle

    if (stops_.find(fromstop) == stops_.end()) {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }

    // this defines two possible states of a discovered stop:
    // ACTIVE (grey) and FINISHED (black)
    // undiscovered stops (white) are absent from the hash table
    enum class State {ACTIVE, FINISHED};

    // stores the visitation status of each discovered stop
    std::unordered_map<StopID, State> state;

    // this is an alias for the type of the inner unordered_map
    // in my outgoing_edges_
    using RouteGroups = std::unordered_map<RouteID, std::vector<StopID>>;

    // frame is needed to store the info needed to explore a stop
    // and resume its exploration after backtracking
    struct Frame {
        StopID stop;                                // current stop
        RouteID incoming_route;                     // route that is used to reach this stop
        RouteGroups::const_iterator route_it;       // current outgoing route
        RouteGroups::const_iterator route_end;      // end of outgoing route groups
        std::size_t next_index = 0;                 // index of the next destination
    };

    // used for stops with no outgoing connections
    const RouteGroups empty;


    // this helper function creates a frame for a newly
    // discovered stop; [&] allows access to surrounding
    // variables by reference and to the members of Datastructures
    auto make_frame = [&](StopID stop, const RouteID& incoming_route) {
        auto it = outgoing_edges_.find(stop);

        // initially, the pointer points to the empty RouteGroup
        const RouteGroups* groups = &empty;

        // if outgoing connection exists, point to its route groups
        if (it != outgoing_edges_.end()) {
            groups = &it->second;
        }

        // init. and return a frame for the stop
        return Frame{
            stop,
            incoming_route,
            groups->cbegin(),
            groups->cend(),
            0
        };

    };

    // DFS works with a LIFO principle
    // I used vector instead of a std::stack because
    // it is useful when reconstrucing the journey
    std::vector<Frame> stack;

    state[fromstop] = State::ACTIVE;
    // create and add the frame of the starting point
    // NO_ROUTE because it's the first stop
    stack.push_back( make_frame(fromstop, NO_ROUTE));

    // while there are stops on the stack, continue
    while (!stack.empty()) {
        // changes to the frame are preserved
        Frame& frame = stack.back();

        // exploration is complete if all outgoing route
        // groups of the current stop have been gone through
        if (frame.route_it == frame.route_end) {
            // marking as black
            state[frame.stop] = State::FINISHED;
            stack.pop_back();
            continue;
        }

        // checking whether all destinations that belong to
        // the current outgoing route have been examined
        if (frame.next_index == frame.route_it->second.size()) {
            ++frame.route_it;
            frame.next_index = 0;
            continue;
        }

        // retrieve the next destination of the current route
        StopID next= frame.route_it->second[frame.next_index];
        const RouteID& route_id = frame.route_it->first;

        // index is incrementedb efore exploring the next stop
        // for the purpose of the same connection not being
        // examined when backtracking
        ++frame.next_index;

        auto state_it = state.find(next);

        // if the stop is absent from the hash table, then
        // it is white
        if (state_it == state.end()) {
            // newly discovered stops are marked grey
            state[next] = State::ACTIVE;
            stack.push_back(make_frame(next, route_id));
            continue;
        }

        // now, if the stop is already grey, then it
        // belongs to the current DFS path and thus 
        // is a cycle
        if (state_it->second == State::ACTIVE) {

            // stores the resulting cycle journey
            std::vector<std::tuple<StopID, RouteID, Distance>> result;
            result.reserve(stack.size() + 1);

            Distance  total_distance = 0;

            // iterating through the stack from the starting stop
            // to the current stop to reconstruct the journey for a cycle
            for (std::size_t i = 0; i < stack.size(); ++i) {
                StopID current = stack[i].stop;

                // starting point has a cumulative distance of 0;
                // for subsequent stops, add the distance between 
                // previous and current stop
                if (i > 0) {
                    total_distance += distance_between_stops(stack[i - 1].stop, current);
                }

                // the incoming route of the next stop is the outgoing route
                // of the current stop. if this is the last stop on the stack,
                // then route_id is used
                RouteID route;

                if (i + 1 < stack.size()) {
                    route =stack[i + 1].incoming_route;
                }
                else {
                    route = route_id;
                }

                // current stop, its outgoing route, and cumulative distance
                // is added to the result
                result.push_back({current, route, total_distance});
            }

            // add the distance of the connection that closes the cycle
            total_distance += distance_between_stops(frame.stop, next);
            result.push_back({next, NO_ROUTE, total_distance});

            return result;
        }
    }

    // this means that all reachable stops have been explored
    // without any cycles detected
    return {};
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_shortest_distance(StopID fromstop, StopID tostop)
{
    // replace with your implementation
    // Dijkstra's algorithm 

    if (stops_.find(fromstop) == stops_.end() || stops_.find(tostop) == stops_.end()) {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }

    // stores the shortest known distance from the starting stop
    // to each discovered stop.
    std::unordered_map<StopID,long long> distances;

    // stores the predecessor of each discovered stop and the route
    // to reach it. the predecessor here can change in contrast with
    // journey_any() in case a shorter journey to the stop is found
    std::unordered_map<StopID, std::pair<StopID, RouteID>> previous;

    // this ordered set acts as a minimum-priority queue.
    // it stores discovered stops whose shortest distances are not
    // finalized. stop with the smallest distance is at the beginning
    std::set<std::pair<long long, StopID>> candidates;

    distances[fromstop] = 0;
    previous[fromstop] = {fromstop, NO_ROUTE};
    candidates.insert({0, fromstop});

    // if there are still candidates to process, continue
    while (!candidates.empty()) {
        // begin() points to the candidate with the smallest distance
        auto first = candidates.begin();

        // retrieve its cumulative distance from the starting point
        long long current_distance = first->first;

        // retrieve ID
        StopID current = first-> second;

        // remove from the candidate set 
        // its shortest distance is finalized, as all connection
        // distances are non-negative
        candidates.erase(first);

        // if the destination is finalized, the shortest journey
        // can be reconstructed
        if (current == tostop) {
            return build_journey(fromstop, tostop, previous);
        }

        // finding the outgoing connections
        auto it = outgoing_edges_.find(current);

        // no outgoing connection => proceed to the next candidate
        if (it == outgoing_edges_.end()) {
            continue;
        }

        // iterating over all route groups departing from
        // the current stop
        for (const auto& route : it->second) {
            // iterating over the destinations that can be reached
            // frm the current stop ON this route
            for (StopID next :route.second) {

                // calculate the cumulative distance to the next step
                // if it's reached through the current stop
                long long candidate_distance = current_distance + distance_between_stops(current, next);

                //checking whether a journey to the next stop has 
                // already been found
                auto distance_it = distances.find(next);

                // updating the distance if the next stop has not
                // been discovered yet OR if the newly found journey
                // to it is shorter than the previous one 
                if (distance_it == distances.end() || candidate_distance < distance_it ->second) {
                    // if already discovered, old distance is replaced
                    if (distance_it != distances.end()) {
                        // updating the ordered set
                        candidates.erase({distance_it->second, next});

                        // updating the shortest distance currently known
                        distance_it->second = candidate_distance;
                    }
                    else {
                        // new entry is created in the hash table if stop has
                        // not been found before
                        distances[next] = candidate_distance;
                    }
                    // record the current stop as the predecessor and the route
                    // used to reach the next stop
                    previous[next] = {current, route.first};


                    // insert the candidate with its newly discovered distance
                    candidates.insert({candidate_distance, next});
                }
            }
        }
    }
    // if all reachable stops have been processed and
    // no destination was reached, no journey exists
    return {};

}


