#pragma once

#include <string>
#include <cstdint>
#include <chrono>

class UserProfile{
    private:
    std::string id_;
    std::string homeCountry_;
    std::chrono::system_clock::time_point createdAt_;
    public:

    UserProfile(std::string id, std::string homeCountry, std::chrono::system_clock::time_point createdAt);

    const std::string & getId() const;
    
    const std::string & getHomeCountry() const;

    std::chrono::system_clock::time_point
        getCreatedAt() const; 

};