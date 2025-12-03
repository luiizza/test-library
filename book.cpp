#include "book.h"
#include <iostream>
#include <algorithm>
#include <regex>

// Book methods
void Book::setBookDetails(std::string t, std::string a, std::string i, std::string d) {
    // Check for empty fields
    if (t.empty() || a.empty() || i.empty() || d.empty()) {
        std::cout << "Error initializing book";
        if (!t.empty()) std::cout << " \"" << t << "\"";
        std::cout << ": One or more fields are empty.\n";
        available = false;
        return;
    }

    // Validate date format: YYYY-MM-DD
    std::regex datePattern("^\\d{4}-\\d{2}-\\d{2}$");
    if (!std::regex_match(d, datePattern)) {
        std::cout << "Error initializing book \"" << t << "\": Invalid date format. Use YYYY-MM-DD.\n";
        available = false;
        return;
    }

    // ISBN must be numeric
    std::regex isbnPattern("^\\d+$");
    if (!std::regex_match(i, isbnPattern)) {
        std::cout << "Error initializing book \"" << t << "\": ISBN must be numeric.\n";
        available = false;
        return;
    }

    title = t;
    author = a;
    ISBN = i;
    dateAdd = d;
    available = true;
}

void Book::displayDetails() const {
    if (!available) {
        std::cout << "Error: Cannot display book details. Book is marked as unavailable.\n";
        return;
    }

    std::cout << "Title: " << title << "\n";
    std::cout << "Author: " << author << "\n";
    std::cout << "ISBN: " << ISBN << "\n";
    std::cout << "Date Added: " << dateAdd << "\n";
    std::cout << "Availability: " << (available ? "Available" : "Unavailable") << "\n";
}

void Book::borrowBook() {
    if (available) {
        available = false;
        std::cout << "Book borrowed successfully!\n";
    }
    else {
        std::cout << "Sorry, book is currently unavailable.\n";
    }
}

void Book::returnBook() {
    available = true;
    std::cout << "Book returned successfully!\n";
}

std::string Book::getTitle() {
    return title;
}

bool Book::isAvailable() const {
    return available;
}

// HardcopyBook methods
void HardcopyBook::setShelfNumber(std::string shelf) {
    shelfNumber = shelf;
}

std::string HardcopyBook::getShelfNumber() const {
    return shelfNumber;
}

// EBook methods
void EBook::setLicenseEndDate(std::string date) {
    licenseEndDate = date;
}

std::string EBook::getLicenseEndDate() const {
    return licenseEndDate;
}

// Quick Sort implementation
int partition(Book* arr[], int low, int high) {
    std::string pivot = arr[high]->getTitle();
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j]->getTitle() < pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(Book* arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}