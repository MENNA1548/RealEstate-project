#include "AddEditDelete.h"
using namespace std;
void AddEditDelete::addProperty(map<int, property>& properties)
{
	property p;
	cout << "Enter New Listing ID : "; cin >> p.id;
	if (properties.count(p.id)) {
		cout << "ID Already Exists";
		return;
	}
	cin.ignore();

	cout << "Name : "; getline(cin, p.name);
	cout << "Location : "; getline(cin, p.location);

	cout << "Num Of Rooms : "; cin >> p.rooms;
	cin.ignore();
	cout << "Num Of Baths : "; cin >> p.baths;
	cin.ignore();
	cout << "Area in m^2 : "; cin >> p.area;
	cin.ignore();
	cout << "Price : "; cin >> p.price;
	cin.ignore();

	properties[p.id] = p;
	cout << "\nProperty added.\n";
}

void AddEditDelete::editProperty(map<int, property>& properties)
{
	int tmpid;
	cout << "Enter The ID of the listing you want to edit : "; cin >> tmpid;
	if (!properties.count(tmpid)) {
		cout << "No Listing Exists With this ID !";
		return;
	}

	cout << "Name : "; getline(cin, properties.at(tmpid).name);
	cout << "Location : "; getline(cin, properties.at(tmpid).location);
	cin.ignore();

	cout << "Num Of Rooms : "; cin >> properties.at(tmpid).rooms;
	cin.ignore();
	cout << "Num Of Baths : "; cin >> properties.at(tmpid).baths;
	cin.ignore();
	cout << "Area in m^2 : "; cin >> properties.at(tmpid).area;
	cin.ignore();
	cout << "Price : "; cin >> properties.at(tmpid).price;
	cin.ignore();

}



void AddEditDelete::deleteProperty(map<int, property>& properties) {
	int id;
	cout << "Enter ID to delete: ";
	cin >> id;

	if (!properties.count(id)) {
		cout << "Property not found.\n";
		return;
	}

	properties.erase(id);
	cout << "Property deleted.\n";
}
