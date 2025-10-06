
#include "MyStationParser.hpp"
#include <iostream>


int main() {
    travel::MyStationParser parser;
    

    
    try {
        parser.read_stations("s.csv");
    } catch (const std::runtime_error& e) {
        std::cerr << "Failed to read station data: " << e.what() << std::endl;
        return 1;  
    } catch (const std::exception& e) {
        std::cerr << "General error while reading station data: " << e.what() << std::endl;
        return 1;
    }

   
    try {
        parser.read_connections("c.csv");
    } catch (const std::runtime_error& e) {
        std::cerr << "Failed to read connection data: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "General error while reading connection data: " << e.what() << std::endl;
        return 1;
    }

   
    try {

        // passage par nom. 

        std::string start = "saint-lazar";  
        std::string end = "jusieu";         // jusqu'a 3 erreur d'orthographe possible (chiffre qu'on peut bien evvidement changer)
        parser.compute_and_display_travel(start, end);  


            // passage par ID (decommenter les 3 lignes en dessous pour tester).

       //uint64_t start_id = 1722;
       //uint64_t end_id = 2062;
       //parser.compute_and_display_travel(start_id, end_id);  
        
    } catch (const std::invalid_argument& e) {
        std::cerr << "Invalid argument while computing travel: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "General error while computing travel: " << e.what() << std::endl;
        return 1;
    }
    
        
      
      
   
   

    return 0;
}
