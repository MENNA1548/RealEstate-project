#pragma once
#include <map>
#include <string>
#include "property.h"

class Admin {
private:
    static std::string adminUsername;
    static std::string adminPassword;

public:
    static bool login(const std::string& username, const std::string& password);
    static void adminDashboard(std::map<int, property>& pendingProperties, std::map<int, property>& approvedProperties);
    static void managePendingProperties(std::map<int, property>& pendingProperties, std::map<int, property>& approvedProperties);
    static void manageApprovedProperties(std::map<int, property>& approvedProperties);
};

