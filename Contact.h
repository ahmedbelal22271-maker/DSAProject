

#ifndef CONTACT_H
#define CONTACT_H

#include <iostream>
#include <string>

using namespace std;

class Contact {
private:
  string name;
  string phone;
  string email;

public:
  // Default constructor
  Contact();

  // Parameterized constructor
  Contact(const string &name, const string &phone, const string &email);

  // --- Getters ---
  string getName() const;
  string getPhone() const;
  string getEmail() const;

  // --- Setters ---
  void setName(const string &name);
  void setPhone(const string &phone);
  void setEmail(const string &email);

  // Display the contact information to the console
  void display() const;

  // Convert contact to a file-friendly string format (CSV)
  string toFileString() const;

  // Parse a contact from a file-friendly string format (CSV)
  static Contact fromFileString(const string &line);
};

#endif // CONTACT_H
