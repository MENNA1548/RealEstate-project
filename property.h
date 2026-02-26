#pragma once
#include<string>
#include<sstream>
#include<iostream>
#include<map>
using namespace std;
class property
{
public:
	string name;
	string location;
	int id;
	int rooms;
	int baths;
	int area;
	long price;

	void display() const;
	string toCSV() const;

	static void displayAll(const map<int, property>& properties);
};

