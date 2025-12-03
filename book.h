#pragma once
#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
protected:
    std::string title;
    std::string author;
    std::string ISBN;
    std::string dateAdd;
    bool available;

public:
    void setBookDetails(std::string t, std::string a, std::string i, std::string d);
    void borrowBook();
    void returnBook();
    std::string getTitle();
    bool isAvailable() const;
    void displayDetails() const; // New update
    virtual ~Book() {}
};

// Subclass for physical books
class HardcopyBook : public Book {
private:
    std::string shelfNumber;

public:
    void setShelfNumber(std::string shelf);
    std::string getShelfNumber() const;
};

// Subclass for digital books
class EBook : public Book {
private:
    std::string licenseEndDate;

public:
    void setLicenseEndDate(std::string date);
    std::string getLicenseEndDate() const;
};

// Sorting function declarations
void quickSort(Book* arr[], int low, int high);
int partition(Book* arr[], int low, int high);

#endif
