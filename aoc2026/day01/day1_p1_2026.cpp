#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <string>
    #include <vector>




/***
 * NOTE: I know this can be done better, cleaner, faster, etc, but I want to take the time to learn and practice cpp concepts and constructs
 * so there will be a lot of unessesary things that can be entirely removed and it would still work. Im learnin over here!
 * --- Day 1: Dusty Shed ---

 "So, you know how we've been having such bad weather?" The Elf's hat is almost blown off her head as she leads you further into the outskirts of the North Pole complex. "The planes haven't been able to fly for a while, which means we're getting quite low on supplies. If we don't get new parts soon, we won't have time to make all the presents for Christmas!"

 She leads you around a corner and toward a building you've never been inside. "Of course, we haven't always used planes." You almost trip over a long piece of metal as she slowly pushes open a rusty door on the side of the building. It takes your vision a few moments to adjust to the darkness; at first, all you can make out is dust and cobwebs.

 "That brings us to our backup plan." You finally manage to resolve the large machine in the middle of the room: it's a giant Christmas train! Elves are hurriedly cleaning, organizing, loading, and otherwise preparing the train for immediate departure.

 The Elf carefully leads you through the chaos. "There's an old rail network that reaches enough of the important facilities near here to get us what we need, if you're quick." Clearly, the Elves have already decided that you will be going on this mission.

 To save Christmas, the Elves need you to return with the supplies they need by December 12th.

 Collect stars by solving puzzles. Two puzzles will be made available on each day; the second puzzle is unlocked when you complete the first. Each puzzle grants one star. Good luck!

 There are only six more types of things that the Elves need to find and load on the train before it can depart. All of the crates, tanks, boxes, and bins are labeled with the ID number of the type of thing they contain; the Elves have even found a list of each container's ID number (your puzzle input) for you to reference.

 Unfortunately, although there was clearly a careful inventory management system at work here once, those records seem to have been lost, and so nobody remembers what each ID actually means.

 You approach a group of Elves searching for the contraptions, gizmos, and apparatuses. They have had no luck searching through the hundreds of crates, but one of the Elves seems to recall that they used to have a lot of apparatuses and gizmos and contraptions.

 Maybe there's a faster way to find what they're looking for: identify the three most common IDs in the list. For example:

 57
 57
 55
 57
 76
 78
 57
 45
 43
 78
 43
 76
 43
 78
 57
 45
 57
 76
 43
 43
 76

 In this list, the three most common IDs are 76, 57, and 43. Surely, these are the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs together gives 186276.)

 Analyze your list of IDs. What do you get if you multiply together the three IDs which appear most often?
 */

int main(){
    /***
     * Polymorphic Resources (PMR)
     * Link to resource: https://www.cppstories.com/2020/06/pmr-hacking.html/
     * Learnt about polymorphic allocators.
     * Essentially allocators control how memory is aquired and removed for a given type/class (containers and other allocator-aware types)
     * Container - A set of data structures provided by the CPP library that have the ability to change size during program execustion.
     * A few examples of containers include Lists, Sets, Vector, and Array (stdlib provided not the one built into the language)
     * How memory management is done for containers (and other allocator aware things) is through an allocator object.
     * Polymorphic allocators are layer of abstraction on top, that lets the same types have different allocators during run time,
     * or to even change allocators while the program runs!
     * Is this really needed for advent of code day 1 part 1? NOPE! I just wanted to learn about something I haven't seen before :D
    **/
    std::pmr::vector<int> parsed_input;
    std::cout << parsed_input.get_allocator().resource() << "\n"; //get allocator and see its memory location, can compare to see if two types have the same allocator (i think).

    std::map<int,int> unique_id_counts; // to count up unique how many items of each id there are
    std::vector<std::pair<int,int>> unique_id_counts_sorted; // to help sort the map by value

    // file for day one part 1 input
    std::ifstream input("day1_input.inp.txt");

    // If file does not get opened, return 1
    if(!input.is_open()){
        std::cerr << "Couldn't open input file!";
        return 1;
    }
    std::string line;
    while(std::getline(input, line)){
        // convert ine to int and add it back of the vector
        parsed_input.push_back(std::stoi(line));
    }

    // Very uneccesary but good to know! (mabye!)
    parsed_input.shrink_to_fit();

    /***
     * Learning to use iterators,
     * iterator is a pointer to the a specific element in the container
     * iter++ (or ++iter) moves the iterator to the next element in the container
     * iterators can be dereferenced to access the element the iterator is pointing at.
     * A iterator to the first and last elements of a data structure class can be accessed using begin() and end() respectively
     * Note: that begin() and end() are methods of the data structure, not the iterator
     * COnstant versions of begin() and end() are cbegin() and cend() respectively
     * These are way less complicated than I thought
    */
    for (auto iter = parsed_input.begin(); iter !=parsed_input.end(); iter++){
        int item_id = *iter; // dereferencing iter returns an int! :D

        // check if item_id exists in the map add one to it
        //  else map silently inserts a zero if key is missing
        unique_id_counts[item_id]++;
    }

    // https://www.geeksforgeeks.org/cpp/sorting-a-map-by-value-in-c-stl/
    // Its still feels unsettling that I can just push the key/value of a Map into a vector of
    // int,int pairs. Is it because of the type definition being the same that its okay?
    // nevermind, each entry in map is defined as std::pair<T1, T2>. So when I dereference iter, it does
    // return a std::pair<int, int> and thus matches with the vector type.
    for (auto iter: unique_id_counts){
        unique_id_counts_sorted.push_back(iter);
    }


    // sort takes 2 iterators, start and end, as well as an optional comparer function if you dont want default order
    // The default sort order for std::pair<T1,T2> is ascending lexographical order of T1 followed by T2, however,
    // I want to sort by T2 (value) first, I need to create a new comparision function (which is defined as a lambda function below)
    // TODO: create and use a utils to sort std:pairs by their second value for any type.
    std::sort(unique_id_counts_sorted.begin(), unique_id_counts_sorted.end(),
        [](std::pair<int,int>p1, std::pair<int,int>p2) -> bool{return p1.second>p2.second;});

    std::cout << unique_id_counts.size() <<"\n" <<
        unique_id_counts_sorted.begin()->second << " " <<
        unique_id_counts_sorted.end()->second << "\n";

    int result = 1;
    for (int i = 0; i < 3; i++){
        result *= unique_id_counts_sorted[i].first;
    }
    std::cout<< result << "\n";


}
