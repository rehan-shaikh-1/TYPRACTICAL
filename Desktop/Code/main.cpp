#include <iostream>
#include <map>
#include <unordered_map>
using namespace std;

int main() {
    // creation of map
    unordered_map<string, int> mp;

    
    // insertion
    // 1
    pair<string,int> p = make_pair("rehan", 1);
    mp.insert(p);


    // 2
    pair<string,int> p2("shaikh", 2);
    mp.insert(p2);


    // 3
    mp["bhai"] = 3;


    // update
    mp["bhai"] = 4;


    // accessing
    cout << "rehan: " << mp["rehan"] << endl; // 1
    cout << "shaikh: " << mp.at("shaikh") << endl; // 2


    // unknown key
    // [] creates the key with a default value of 0
    cout << "unknownkey using []: " << mp["unknownkey"] << endl; 
    

    // uncommenting the line below will throw std::out_of_range
    //cout << mp.at("anotherunknown") << endl; 


    // size (will be 4 now, because "unknownkey" was added by the [] operator)
    cout << "Size: " << mp.size() << endl; 


    // to check if a key is present or not
    cout << "Count for rehan: " << mp.count("rehan") << endl; // 1


    if(mp.find("rehan") != mp.end()) {
        cout << "rehan is present" << endl;
    } else {
        cout << "rehan is not present" << endl;
    }


    mp.erase("rehan");
    cout << "Size after erase: " << mp.size() << endl; // 3


    // accessing all elements (order is not guaranteed)
    cout << "\nIterating with range-based for loop:" << endl;
    for(auto i : mp) {
        cout << i.first << " " << i.second << endl;
    }


    // iterators in unordered_map
    cout << "\nIterating unordered_map with iterator:" << endl;
    unordered_map<string,int>::iterator it = mp.begin();
    while(it != mp.end()) {
        cout << it->first << " " << it->second << endl;
        it++;
    }


    // iterators in ordered_map (created a separate map to demonstrate)
    cout << "\nIterating ordered_map (alphabetical order):" << endl;
    map<string,int> ordered_mp;
    ordered_mp["zebra"] = 10;
    ordered_mp["apple"] = 5;
    

    map<string,int>::iterator idx = ordered_mp.begin();
    while(idx != ordered_mp.end()) {
        cout << idx->first << " " << idx->second << endl;
        idx++;
    }
    
    return 0; // Moved to the very end!
}