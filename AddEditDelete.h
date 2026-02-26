#pragma once
#include<map>
#include"property.h"
class AddEditDelete
{
public:
	static void addProperty(map<int, property>& properties);
	static void editProperty(map<int, property>& properties);
	static void deleteProperty(map<int, property>& properties);
};

