

#include "Contact.h"
#include <sstream>

// Default constructor - initializes with empty strings
Contact::Contact() : name(""), phone(""), email("") {}

// Parameterized constructor
Contact::Contact(const string &name, const string &phone, const string &email)
    : name(name), phone(phone), email(email) {}

// --- Getters ---
string Contact::getName() const { return name; }
string Contact::getPhone() const { return phone; }
string Contact::getEmail() const { return email; }

// --- Setters ---
void Contact::setName(const string &name) { this->name = name; }
void Contact::setPhone(const string &phone) { this->phone = phone; }
void Contact::setEmail(const string &email) { this->email = email; }

// Display contact details in a formatted way
void Contact::display() const {
  cout << "  Name  : " << name << endl;
  cout << "  Phone : " << phone << endl;
  cout << "  Email : " << email << endl;
}

// Convert contact to CSV format: name,phone,email
string Contact::toFileString() const {
  return name + "," + phone + "," + email;
}

// Parse a contact from CSV format: name,phone,email
Contact Contact::fromFileString(const string &line) {
  stringstream ss(line);
  string name, phone, email;

  getline(ss, name, ',');
  getline(ss, phone, ',');
  getline(ss, email, ',');

  return Contact(name, phone, email);
}
