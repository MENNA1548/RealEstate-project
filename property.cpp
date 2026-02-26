#include "property.h"
using namespace std;
void property::display() const {
	cout << "\n-------------------------------------\n"
		<< "Showing Property with ID : " << id
		<< "\nName : " << name
		<< "\nLoaction : " << location
		<< "\n" << rooms << "Bed Rooms  " << baths << " Bathrooms \n"
		<< area << "m^2"
		<< "Price : " << price
		<< "\n-------------------------------------\n";
	
}


string property::toCSV() const{
	stringstream ss;
	ss << id << "," << name << "," << location << ","<< rooms << "," << baths << "," << area << "," << price ;
	return ss.str();
}


void property::displayAll(const map<int, property>& properties) {
	property p;
	for (const auto& [id, p] : properties)
		p.display();
}
