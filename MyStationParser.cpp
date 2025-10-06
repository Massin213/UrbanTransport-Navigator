#include "MyStationParser.hpp"

namespace travel {

    void MyStationParser::read_stations(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filename);
        }

        std::string line;
        getline(file, line); 

        while (getline(file, line)) {
            std::istringstream iss(line);
            std::string station_name, station_id_str, metro_line_id, metro_address, metro_line_name;
            
            getline(iss, station_name, ',');
            getline(iss, station_id_str, ',');
            getline(iss, metro_line_id, ',');
            getline(iss, metro_address, ',');
            getline(iss, metro_line_name);
            
            uint64_t station_id = std::stoull(station_id_str);
            Station station_info = {station_name, metro_line_id, metro_address, metro_line_name};
            stations_hashmap[station_id] = station_info;
        }
        file.close();
    }

    void MyStationParser::read_connections(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Unable to open file: " + filename);
        }

        std::string line;
        getline(file, line);

        while (getline(file, line)) {
            std::istringstream iss(line);
            uint64_t from_station, to_station, cost;
            char delimiter;

            if (!(iss >> from_station >> delimiter >> to_station >> delimiter >> cost) || delimiter != ',') {
                std::cerr << "Failed to parse line: " << line << std::endl;
                continue;
            }
            connection_costs[{from_station, to_station}] = cost;
        }
        file.close();
    }

    std::vector<std::pair<uint64_t, uint64_t>> MyStationParser::compute_travel(uint64_t start, uint64_t end) {
         if (start == end) {
                throw std::invalid_argument("Start and end station IDs cannot be the same.");
            }

            std::unordered_map<uint64_t, uint64_t> distances; // Distances minimales jusqu'à chaque station
            std::unordered_map<uint64_t, uint64_t> previous; // Pour reconstruire le chemin
            std::unordered_map<uint64_t, uint64_t> last_cost; // Stocke le coût pour atteindre chaque noeud depuis son prédécesseur
            auto cmp = [&distances](uint64_t left, uint64_t right) { return distances[left] > distances[right]; };
            std::priority_queue<uint64_t, std::vector<uint64_t>, decltype(cmp)> pq(cmp);

            // Initialisation des distances et ajout dans la priority queue
            for (const auto& connection : connection_costs) {
                distances[connection.first.first] = std::numeric_limits<uint64_t>::max();
                distances[connection.first.second] = std::numeric_limits<uint64_t>::max();
            }
            distances[start] = 0;
            pq.push(start);

            while (!pq.empty()) {
                uint64_t current = pq.top();
                pq.pop();

                if (current == end) {
                    break; // Si on atteint la destination, on arrête
                }

                for (const auto& connection : connection_costs) {
                    if (connection.first.first == current) {
                        uint64_t neighbor = connection.first.second;
                        uint64_t new_cost = distances[current] + connection.second;
                        if (new_cost < distances[neighbor]) {
                            distances[neighbor] = new_cost;
                            previous[neighbor] = current;
                            last_cost[neighbor] = connection.second; // Stocker le coût du segment
                            pq.push(neighbor);
                        }
                    }
                }
            }

            // Construire le chemin de retour avec les coûts de segments
            std::vector<std::pair<uint64_t, uint64_t>> path;
            if (distances[end] == std::numeric_limits<uint64_t>::max()) {
                throw std::runtime_error("No path found from start to end.");
            }

            for (uint64_t at = end; at != start; at = previous[at]) {
                path.push_back({at, last_cost[at]}); // Utiliser last_cost pour le coût du segment
            }
            path.push_back({start, 0}); // Le coût de démarrage est 0
            std::reverse(path.begin(), path.end());

            return path;
        }
    

    std::vector<std::pair<uint64_t, uint64_t>> MyStationParser::compute_and_display_travel(uint64_t start, uint64_t end) {
      try {
        auto path = compute_travel(start, end); 
        std::cout << "Best way from " << stations_hashmap.at(start).name << " (line " << stations_hashmap.at(start).line_id << ") to " << stations_hashmap.at(end).name << " (line " << stations_hashmap.at(end).line_id << "):\n";


        uint64_t total_cost = 0; // Accumulateur pour le coût total
        uint64_t segment_cost = 0; // Coût pour le segment actuel
        std::string last_line = stations_hashmap[start].line_name; // Ligne de départ
        std::string first_station_name = stations_hashmap[start].name; // Nom de la station de départ
        std::string last_station_name = first_station_name; // Dernière station affichée

        for (size_t i = 1; i < path.size(); i++) {
            auto& step = path[i];
            auto& current_station = stations_hashmap[step.first];
            auto& current_line = current_station.line_id;

            total_cost += step.second; // Mise à jour du coût 
            segment_cost += step.second; // Accumuler le coût pour ce segment

            if (current_line != last_line && i< path.size()) {
                // Affichage regroupé des segments précédents sur la même ligne
                if (first_station_name != last_station_name) {
                    std::cout << "from " << first_station_name << ", take line " << last_line << " to " << last_station_name << " (" << segment_cost << " seconds)\n";
                } 
                
                // Changement de ligne
                std::cout << "walk to " << current_station.name << ", line " << current_line << " (" << step.second << " seconds)\n";
                // Réinitialisation des marqueurs pour la nouvelle ligne et du compteur de coût du segment
                first_station_name = current_station.name;
                last_line = current_line;
                segment_cost = 0; // Réinitialiser le coût du segment après un changement de ligne
            }
            
            last_station_name = current_station.name; // Mise à jour 
        }

        // Affichage de la dernière segment de trajet
        if (first_station_name != last_station_name) {
            std::cout << "from " << first_station_name << ", take line " << last_line << " to " << last_station_name << " (" << segment_cost << " seconds)\n";
        } else {
            
        }

        std::cout << "Arrived at " << last_station_name << " (Total cost: " << total_cost << " seconds)\n";
        return path; 
    } catch (const std::runtime_error& e) {
        std::cerr << "Error while calculating the route: " << e.what() << '\n';
        return {}; 
    }
    }
      std::string normalize_string(const std::string& str) {
        std::string normalized = str;
        std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::tolower);
        return normalized;
    }

    int l_distance(const std::string& s1, const std::string& s2) {
        const size_t len1 = s1.size(), len2 = s2.size();
        std::vector<std::vector<int>> dp(len1 + 1, std::vector<int>(len2 + 1, 0));

        for (size_t i = 0; i <= len1; ++i) {
            for (size_t j = 0; j <= len2; ++j) {
                if (i == 0) {
                    dp[i][j] = j;
                } else if (j == 0) {
                    dp[i][j] = i;
                } else if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = 1 + std::min({ dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1] });
                }
            }
        }

        return dp[len1][len2];
    }


    uint64_t MyStationParser::find_station_id(const std::string& station_name) {
        std::string normalized_input = normalize_string(station_name);
        int min_distance = std::numeric_limits<int>::max();
        uint64_t closest_station_id = 0;

        // Parcourir toutes les stations et comparer les noms normalisés
        for (const auto& station : stations_hashmap) {
            std::string normalized_station_name = normalize_string(station.second.name);
            int distance = l_distance(normalized_station_name, normalized_input);
            if (distance < min_distance) {
                min_distance = distance;
                closest_station_id = station.first;
            }
        }

        // Si la distance minimale est inférieure à un seuil, on considère que la correspondance est suffisamment proche
        if (min_distance <= 2) {
            return closest_station_id;
        }

        // Si aucune correspondance n'est trouvée, lever une exception
        throw std::invalid_argument("Station not found: " + station_name);
    }


        
       //surcharge de la fonction compute_and_display_travel

    std::vector<std::pair<uint64_t, uint64_t>> MyStationParser::compute_and_display_travel(const std::string& start_name, const std::string& end_name) {
        uint64_t start_id = find_station_id(start_name);
        uint64_t end_id = find_station_id(end_name);
        return compute_and_display_travel(start_id, end_id); // Appeler la version existante de compute_and_display_travel
    }

}
