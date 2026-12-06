#pragma once

#include <string>

namespace model {
    class Author {
        private:
            const std::string id;
            const std::string name;
        public:
            Author(std::string id, std::string name) 
                : id(id), name(name) {} 
            
            const std::string& get_id() const { 
                return id;  
            }

            const std::string& get_name() const {
                return name;
            }
    };
}


