//Exercise: a bookshelf

#include <iostream>
#include <string>
#include <vector>

struct Book {
    std::string title;
    int pages;
};

int main() {
    std::vector<Book> shelf; 
    shelf.push_back({"Harry Potter", 336});
    shelf.push_back({"Dune", 412});
    shelf.push_back({"Matilda", 240});

    for(unsigned int i = 0; i < shelf.size(); ++i){
        std::cout<< shelf[i].title << " " << shelf[i].pages << "\n";
    }

    return 0;
}