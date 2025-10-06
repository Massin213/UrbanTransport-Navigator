#pragma once
#include "Generic_mapper.hpp"
#include <vector>
#include <utility>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <map>
#include <set>
#include <limits>
#include <algorithm>
#include <queue>
#include <vector>
#include <limits>
#include <unordered_map>
#include <string>

namespace travel {
    class MyStationParser : public Generic_mapper {
        std::map<std::pair<uint64_t, uint64_t>, uint64_t> connection_costs;
        std::unordered_map<uint64_t, Station> stations_hashmap;

    public:
        void read_stations(const std::string& filename) override;
        void read_connections(const std::string& filename) override;
        std::vector<std::pair<uint64_t, uint64_t>> compute_travel(uint64_t start, uint64_t end) override;
        std::vector<std::pair<uint64_t, uint64_t>> compute_and_display_travel(uint64_t start, uint64_t end) override;
        std::vector<std::pair<uint64_t, uint64_t>> compute_and_display_travel(const std::string& start, const std::string& end) override;
        uint64_t find_station_id(const std::string& station_name);
        
    };
}
