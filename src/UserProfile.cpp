#include "UserProfile.hpp"

#include <utility>
#include <stdexcept>

UserProfile::UserProfile(std::string id, std::string homeCountry, std::chrono::system_clock::time_point createdAt) :

id_(std::move(id)), homeCountry_(std::move(homeCountry)), createdAt_(createdAt){
    if (id_.empty()){
        throw std::invalid_argument("Empty user ID");
    }
    if (homeCountry_.size() != 2){
        throw std::invalid_argument("Invalid country code");
    }
}

const std::string & UserProfile::getId() const{
    return id_;
}

const std::string & UserProfile::getHomeCountry() const{
    return homeCountry_;
}

std::chrono::system_clock::time_point UserProfile::getCreatedAt() const{
    return createdAt_;
}