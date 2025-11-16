#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <utility>
#include <list>
#include <algorithm>




// Insert missing characters based on ref
int insert_analysis(std::string& in, const std::string& ref){

    int inserts = 0;

    if(in.size() >= ref.size()) return inserts;



    int diff = ref.size() - in.size();
    for(int x = 0 ; x < diff ; x++){
        in.append("#");
    }

    int i = 0;
    while(i < ref.size() && (in.at(in.size() - 1) == '#')){
        if(in.at(i) != ref.at(i)){
            if(in.at(i) == '#'){        // If current pos is #, replace # with missing char
                in.at(i) = ref.at(i);
                inserts++;
            }else{
                if(in.at(in.size() - 1) == '#'){
                    in.insert(in.begin() + i, ref.at(i));
                    in.pop_back();
                    inserts++;
                }
            }
            
        }
        i++;
    }


    return inserts;
}



// Remove missing characters based on ref
int remove_analysis(std::string& in, const std::string& ref){

    int removes = 0;
    if(in.size() <= ref.size()) return removes;


    int i = 0;
    // Loop through all chars of ref or until ref and in are same size
    while(i < ref.size() && (in.size() > ref.size())){

        // When in.at(i) == ref.at(i), ignore and continue
        if(in.at(i) != ref.at(i)){
            in.erase(in.begin() + i);
            i--;
            removes++;
        }

        i++;
    }

    // After iterating through all chars of ref, if there are still extras, cut off all remaining chars
    if(in.size() > ref.size()){
        //std::cout << in.size() - ref.size() << std::endl;
        removes += (in.size() - ref.size());
        in = in.substr(0, ref.size());

    }

    return removes;
}



// Swap characters that will match up with ref
// Important - if no good swaps are detected because string is just that horrible, 
//             it will return a 0. Not because they are matching, but because swaps aren't good
int swap_analysis(std::string& in, const std::string& ref){

    int swaps = 0;
    if(in.size() != ref.size()){
        std::cerr << "Error: swap_analysis(in, ref) - in and ref sizes do not match" << std::endl;
        exit(1);
    }

    for(int x = 0 ; x < in.size() - 1 ; x++){
        if(in.at(x) != ref.at(x)){

            for(int y = x + 1 ; y < in.size() ; y++){
                if(in.at(y) == ref.at(x) && in.at(x) == ref.at(y)){
                    in.at(y) = ref.at(y);
                    in.at(x) = ref.at(x);
                    swaps++;
                }
            }

        }
    }

    return swaps;
}




// Replace letters that don't match with ref
// in must be same size as ref
int replace_analysis(std::string& in, const std::string& ref){

    int replacements = 0;
    if(in.size() != ref.size()){
        std::cerr << "Error: swap_analysis(in, ref) - in and ref sizes do not match" << std::endl;
        exit(1);
    }

    for(int x = 0 ; x < in.size() ; x++){
        if(in.at(x) != ref.at(x)){
            in.at(x) = ref.at(x);
            replacements++;
        }
    }

    return replacements;
}



// Calculate total number of edits required for in to match ref
int edit_count(const std::string& in, const std::string& ref){
    int edits = 0;

    std::string edit_str = in;

    edits += insert_analysis(edit_str, ref);
    edits += remove_analysis(edit_str, ref);
    edits += swap_analysis(edit_str, ref);
    edits += replace_analysis(edit_str, ref);

    return edits;
}





// Searches entire dictionary for words with the least edits required to match 'in'
// Return 2 elements
//      int: number of edits required to match 'in'
//      vector: all pausible words that have int number of edits to match in
std::pair<int, std::list<std::string>> str_match(const std::string& in, std::unordered_map<int, std::list<std::string>>& dict){

    std::list<std::string> similars;

    int smallest = INT16_MAX;

    for(int x = in.size() - 2 ; x <= in.size() + 2 ; x++){
        for(auto ref_it = dict[x].begin() ; ref_it != dict[x].end() ; ref_it++){
            int new_edit_cnt = edit_count(in, *ref_it);
            if(new_edit_cnt < smallest){
                smallest = new_edit_cnt;
                similars.clear();
                similars.push_back(*ref_it);
            }else if(smallest == new_edit_cnt){
                similars.push_back(*ref_it);
            }
        }
    }

    return {smallest, similars};
}









int hash_func(const std::string& dict_word){

    if(dict_word.size() < 2){
        std::cout << "ERROR: hash_func(const string&) - dict_word is less than 2 chars" << std::endl;
        exit(1);
    }

    int first_ascii = dict_word.at(0) - 'A';
    int second_ascii = dict_word.at(1) - 'A';

    return ((first_ascii * 26) + second_ascii);
}





void print_list(const std::list<std::string>& list){
    for(auto it = list.cbegin() ; it != list.cend() ; it++){
        std::cout << *it << std::endl;
    }
}





int main(int argc, char** argv){

    std::string dict_file_name = std::string(argv[1]);

    std::ifstream dict_file(dict_file_name);

    // Initialize hashmap separated by length of word
    std::unordered_map<int, std::list<std::string>> dictionary;
    std::string dict_word;
    while(dict_file >> dict_word){
        dictionary[dict_word.size()].push_back(dict_word);    
    }


    // Initialize hashmap for same 2 letters words
    std::unordered_map<int, std::list<std::string>> similar_dict;
    dict_file.clear();
    dict_file.seekg(0);
    while(dict_file >> dict_word){
        similar_dict[hash_func(dict_word)].push_back(dict_word);
    }





    // GUI section
    int user_input;
    std::cout << "Select program mode\n";
    std::cout << "  1. Strict Assignment 8 program (use this one to grade)\n";
    std::cout << "  2. The better version of this assignment (for fun)\n";
    std::cout << ": ";
    std::cin >> user_input;

    if(user_input == 1){

        std::cout << "Enter word: ";
        std::string input;
        std::cin >> input;
        std::transform(input.begin(), input.end(), input.begin(), ::toupper);

        auto result = str_match(input, dictionary);

        if(result.first == 0){  // Word was found in dictionary
            std::cout << "True (word exists in dictionary)\n";
            std::cout << "Words that share first 2 letters of \"" << input << "\"\n";
            print_list(similar_dict[hash_func(input)]);
        }else if(result.first < 3){     // auto-correction suggestion
            std::cout << "The word \"" << input << "\" does not exist in dictionary\n";
            std::cout << "Do you mean \"" << *result.second.begin() << "\"?\n";
            std::cout << "Please type \"yes\" or \"no\"\n";
            std::cout << ": ";
            std::string input2;
            std::cin >> input2;
            if(input2 == "yes"){
                std::cout << "true (word exists in dictionary)\n";
                std::cout << "Words that share first 2 letters of \"" << *result.second.begin() << "\"\n";
                print_list(similar_dict[hash_func(*result.second.begin())]);
            }else{
                std::cout << "false (desired word not in dictionary)" << std::endl;
            }
        }else{                  // No matching words exists
            std::cout << "false (desired word not in dictionary)" << std::endl;            
        }        
        


    }else if(user_input == 2){

        std::cout << "Enter word to search: ";
        std::string input;
        std::cin >> input;
        std::transform(input.begin(), input.end(), input.begin(), ::toupper);

        auto result = str_match(input, dictionary);
        
        std::string confidence;
        switch(result.first){
            case 0:
                confidence = "100% CERTAIN";
                break;
            case 1:
                confidence = "VERY CERTAIN";
                break;
            case 2:
                confidence = "PARTIALLY CERTAIN";
                break;
            case 3:
                confidence = "UNCERTAIN";
                break;
            default:
                confidence = "VERY UNCERTAIN";
                break;
        }


        std::cout << "\n\n=================================\n";
        std::cout << "Analysis report\n";
        std::cout << "---------------------------------\n";
        std::cout << "Suggested words: \n";
        print_list(result.second);
        std::cout << "---------------------------------\n";
        std::cout << "Edits required: " << result.first << '\n';
        std::cout << "Confidence level: " << confidence << '\n';
        std::cout << "=================================\n" << std::endl;
        

    }else{
        std::cout << "Invalid input. Please restart program." << std::endl;
        return 1;
    }




    

}