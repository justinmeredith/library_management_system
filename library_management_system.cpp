// LinkedList Assignment by Justin Meredith
// November 9th, 2025

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// A node class for a linked list that stores a library book
class Book {
    public:
        string title;
        string author;
        string year;
        string price;
        Book* next_book;

        Book(string input_title, string input_author, string input_year, string input_price) {
            title = input_title;
            author = input_author;
            year = input_year;
            price = input_price;
        };
};
// A linked list class built to store Book instances
class LinkedList {
    public:
        Book* head = nullptr;
        int list_length = 0;

        vector<Book*> findBook(string book_title) {
            Book* current = head;
            Book* previous = nullptr;
            vector<Book*> book_location;
            if (this->isEmpty()) {
                return book_location;
            }
            
            while (current != nullptr && current->title != book_title) {
                previous = current;
                current = current->next_book;
            }

            if (current == nullptr) {
                cout << endl << book_title << " was not found in our catalog." << endl;
                return book_location;
            } else {
                book_location.push_back(current);
                book_location.push_back(previous);
                return book_location;
            }
        } 

        void push(vector<string> line_of_book_data) {
            Book* temp = new Book(line_of_book_data.at(0), line_of_book_data.at(1), line_of_book_data.at(2), line_of_book_data.at(3));
            temp->next_book = head;
            head = temp;
            list_length++;
        }

        Book* pop(string book_title) {
            vector<Book*> book_to_remove = findBook(book_title);
            // If the book was found
            if (book_to_remove.size() != 0) {
                list_length--;
                // If the book being removed is the head of the list
                if (book_to_remove.at(1) == nullptr) {
                    // Head moves to the next book in the list, leaving the previous head behind
                    head = book_to_remove.at(0)->next_book;
                } else {
                    // Otherwise, the book before the book being removed is linked to the book after the book being removed, 
                    // skipping over the book being removed and leaving it behind
                    book_to_remove.at(1)->next_book = book_to_remove.at(0)->next_book;
                }
                return book_to_remove.at(0);
            } else {
                return nullptr;
            }
        }

        bool isEmpty() {
            if (head == nullptr) {
                cout << "The library is empty and does not have any available books." << endl;
                return true;
            } else {
                return false;
            }
        }

        int listLength() {
            return list_length;
        }
};

// Loads in the list of books and stores the list in a linked list
void init(string file_name, LinkedList& book_list) {
    vector<string> line_of_book_data;
    ifstream input_book_list(file_name);
    string current_line;
    string book_data;

    while (getline(input_book_list, current_line)) {
        stringstream current_line_stream(current_line);
        while (getline(current_line_stream, book_data, ',')) {
            if (book_data[0] == ' ') {
                book_data.erase(0, 0);
            }

            line_of_book_data.push_back(book_data);
        }
        book_list.push(line_of_book_data);
        line_of_book_data.clear();
    }
}

// Takes a string of information about a new book and adds it as a linked list Book node
void sellABook(LinkedList& book_list) {
    vector<string> new_book;
    cout << "Please enter the name of the book you want to sell to the library," << endl;
    cout << "in the following order, separated by commas: 'Title, Author, Year Published, Price of Book'." << endl;
    cout << "After you've typed this information, press the 'return' key: ";
    string input_book;
    getline(cin, input_book);
    stringstream stream_input_book(input_book);
    string book_data;
    while (getline(stream_input_book, book_data, ',')) {

        // Remove the space between a comma and the start of the next piece of metadata, if the space exists
        if (book_data[0] == ' ') {
            book_data.erase(0, 0);
        }
        new_book.push_back(book_data);
    }
    // Check if the library already owns this book to avoid a duplicate copy
    vector<Book*> book_already_in_library = book_list.findBook(new_book.at(0));
    if (book_already_in_library.size() != 0) {
        cout << endl << "This book is already in our catalog." << endl;
        cout << "Please only sell books to the library that are not in our catalog." << endl;
        return;
    } else if (new_book.size() < 4) {
        cout << endl << "It looks like you didn't enter all of the book details we need to purchase this book." << endl;
        cout << "Please be sure to include the book's Title, Author, Year Published, and Price, in that order." << endl;
        return;
    } else {
        book_list.push(new_book);
        cout << endl << "Your book was successfully sold to the library. Thanks!" << endl;
    }
}

void clearCin() {
    cin.clear();
}

int main() {
    string menu_break = "\n\n- - - - - - - - - - - - - - - - - - - - - - - - - - - - -\n\n";
    bool running = true;
    LinkedList main_list;
    LinkedList rent_list;
    init("real_books_inventory.txt", main_list);
    cout << endl << endl << "|| Welcome to the Library Management System ||";
    cout << menu_break;

    while (running) {
        string user_input;
        clearCin();
        cout << "| Main Menu |" << endl;
        cout << "   1. Buy a book" << endl;
        cout << "   2. Sell a book" << endl;
        cout << "   3. Rent a book" << endl;
        cout << "   4. Return a book" << endl;
        cout << "   5. How many books are in the library?" << endl;
        cout << "   0. Exit" << endl << endl;
        cout << " > ";

        getline(cin, user_input, '\n');

        cout << menu_break;

        if (user_input == "0") {
            cout << "Thanks for stopping by!";
            running = false;
        } else if (user_input == "1") {
            clearCin();
            string input_book_title;
            cout << "Please type the title of the book you would like to purchase exactly as it appears," << endl;
            cout << "then press the 'return' key: ";
            getline(cin, input_book_title);
            Book* purchased_book = main_list.pop(input_book_title);
            if (purchased_book != nullptr) {
                cout << endl << "Your book was successfully purchased. Happy reading!" << endl;
            } else {
                cout << endl << "Sorry, this book is not available for purchase." << endl;
            }
        } else if (user_input == "2") {
            clearCin();
            sellABook(main_list);
        } else if (user_input == "3") {
            clearCin();
            string input_book_title;
            cout << "Please type the title of the book you would like to rent exactly as it appears," << endl;
            cout << "then press the 'return' key: ";
            getline(cin, input_book_title);
            Book* rented_book = main_list.pop(input_book_title);
            if (rented_book != nullptr) {
                vector<string> rented_book_data = {rented_book->title, rented_book->author, rented_book->year, rented_book->price};
                rent_list.push(rented_book_data);
                cout << endl << "Your book was successfully rented. Happy reading!" << endl;
            } else {
                cout << endl << "Sorry, this book is not available to rent." << endl;
            }
        } else if (user_input == "4") {
            clearCin();
            string input_book_title;
            cout << "Please type the title of the book you would like to return exactly as it appears," << endl;
            cout << "then press the 'return' key: ";
            getline(cin, input_book_title);
            Book* returned_book = rent_list.pop(input_book_title);
            if (returned_book != nullptr) {
                vector<string> returned_book_data = {returned_book->title, returned_book->author, returned_book->year, returned_book->price};
                main_list.push(returned_book_data);
                cout << endl << "Your book was successfully returned. Thank you for supporting your local library!" << endl;
            } else {
                cout << endl << "Sorry, this book is not available to return." << endl;
            }
        } else if (user_input == "5") {
            if (main_list.list_length > 1) {
                cout << endl << "There are " << main_list.list_length << " books currently available to rent or purchase in the library." << endl;
            } else if (main_list.list_length == 1) {
                cout << endl << "There is " << main_list.list_length << " book currently available to rent or purchase in the library." << endl;
            } else {
                cout << endl << "There are no books currently available to rent or purchase in the library." << endl;
            }

            if (rent_list.list_length > 1) {
                cout << endl << "There are " << rent_list.list_length << " books currently checked out and unavailable for renting and purchasing." << endl;
            } else if (rent_list.list_length == 1) {
                cout << endl << "There is " << rent_list.list_length << " book currently checked out and unavailable for renting and purchasing." << endl;
            } else {
                cout << "There are no books currently checked out." << endl;
            }
        } else {
            cout << " / / ERROR / /: Please type the number that corresponds to your menu selection and press the 'return' key." << endl;
            cout << "                For instance, to buy a book, type '1' and then press 'return'.";
        }
        clearCin();
        cout << menu_break;
    }

    return 0;
}