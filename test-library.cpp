//Runs the program and interacts with the user

#include <iostream>
#include <string>
#include "book.h"

// Sorting function by title (bubble sort)
void sortBooks(Book* books[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (books[j]->getTitle() > books[j + 1]->getTitle()) {
                Book* temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
}

int main() {
    Book* ascendingBooks[3];
    Book* descendingBooks[3];
    Book* mixedBooks[3];

    // Ascending order
    ascendingBooks[0] = new HardcopyBook();
    ascendingBooks[0]->setBookDetails("Echoes", "Lucas Martins", "123", "2025-10-01");

    ascendingBooks[1] = new EBook();
    ascendingBooks[1]->setBookDetails("Paper Wings", "Julia Costa", "124", "2025-10-02");

    ascendingBooks[2] = new HardcopyBook();
    ascendingBooks[2]->setBookDetails("Silent Moon", "Ana Ribeiro", "125", "2025-10-03");

    // Descending order
    descendingBooks[0] = new HardcopyBook();
    descendingBooks[0]->setBookDetails("Silent Moon", "Ana Ribeiro", "125", "2025-10-03");

    descendingBooks[1] = new EBook();
    descendingBooks[1]->setBookDetails("Paper Wings", "Julia Costa", "124", "2025-10-02");

    descendingBooks[2] = new HardcopyBook();
    descendingBooks[2]->setBookDetails("Echoes", "Lucas Martins", "123", "2025-10-01");

    // Mixed order
    mixedBooks[0] = new EBook();
    mixedBooks[0]->setBookDetails("Paper Wings", "Julia Costa", "124", "2025-10-02");

    mixedBooks[1] = new HardcopyBook();
    mixedBooks[1]->setBookDetails("Silent Moon", "Ana Ribeiro", "125", "2025-10-03");

    mixedBooks[2] = new HardcopyBook();
    mixedBooks[2]->setBookDetails("Echoes", "Lucas Martins", "123", "2025-10-01");

    // Ask user which array to sort and interact with
    int arrayChoice;
    std::cout << "\nChoose array to sort:\n";
    std::cout << "1. Ascending\n2. Descending\n3. Mixed\nChoice: ";
    std::cin >> arrayChoice;
    std::cin.ignore();

    Book** Library = nullptr;

    if (arrayChoice == 1) {
        sortBooks(ascendingBooks, 3);
        Library = ascendingBooks;
        std::cout << "\nSorted Ascending Titles:\n";
    }
    else if (arrayChoice == 2) {
        sortBooks(descendingBooks, 3);
        Library = descendingBooks;
        std::cout << "\nSorted Descending Titles:\n";
    }
    else if (arrayChoice == 3) {
        sortBooks(mixedBooks, 3);
        Library = mixedBooks;
        std::cout << "\nSorted Mixed Titles:\n";
    }
    else {
        std::cout << "Invalid choice. Exiting.\n";
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        std::cout << Library[i]->getTitle() << "\n";
    }

    // Menu loop
    while (true) {
        std::cout << "\nOptions:\n";
        std::cout << "1. Borrow a book\n";
        std::cout << "2. Display book details\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose an option: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 0) {
            std::cout << "Exiting program...\n";
            break;
        }

        std::string inputTitle;
        std::cout << "Enter book's title: ";
        std::getline(std::cin, inputTitle);

        bool found = false;
        for (int i = 0; i < 3; i++) {
            if (Library[i]->getTitle() == inputTitle) {
                found = true;
                if (choice == 1) {
                    Library[i]->borrowBook();
                }
                else if (choice == 2) {
                    Library[i]->displayDetails();
                }
                break;
            }
        }

        if (!found) {
            std::cout << "Book not found.\n";
        }
    }

    // Clean up
    for (int i = 0; i < 3; i++) {
        delete ascendingBooks[i];
        delete descendingBooks[i];
        delete mixedBooks[i];
    }

    return 0;
}