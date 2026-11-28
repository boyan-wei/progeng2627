#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <sstream> 

// EACH STRING CAN BE TREATED AS A 'VECTOR'. eg char can be found in string[i]


// new improved
int find_horizontal (std::string grid_j, std::string word_i){
    int first_char_position = -1; // if returns -1 then no word found
    int count = 0; //this count goes up for each letter in a row correct, if in the end equal to word size then word is found
    
    for(int i=0;  i<grid_j.size();i++){ // check 0:0 if correct go to new loop and check 1:1 so on. if fail go back and check 0:1 > 1:2
        // i is start position of the search. 
        for(int j=0; j< word_i.size(); j++){ // for each letter in word check from 0 to size on grid char (i+j). i.e. the 0:1>1:2
            if( i+j < grid_j.size() && word_i[j] == grid_j[i+j] ){ // the i is the start of the loop to check. 
                count = count +1; // if they are equal add 1 to count     
            }            
        }
        // here if count = size then at this grid position the word starts and is finished
        if(count == word_i.size()){
            first_char_position = i; // if count is same as word size - so word is found - then first char is at i 
        }
        count = 0; // reset everytime
    }
    
    return first_char_position; // return first char
}

// find verticle words
int find_verticle(const std::vector<std::string>& grid, std::string word_i, int k){
    int first_char_position = -1;
    int count =0;

    for(int i =0; i<grid.size(); i++){ // for i =0 to the number of indexes, as that would be the same as column length. i is the start position of checks
        for(int j=0; j<word_i.size();j++){ // j is for the inside check. start at i and keep going down j is that counter
            if(i+j < grid.size() && word_i[j]==grid[i+j][k]){ // i+j needs to be less than the grid column. stay in column k. and go down in grid[i+j]
            count = count +1; // if wordj is equal to char on index,column then add 1 to count
            }
        }
        if(count == word_i.size()){
            first_char_position = i;
        }
        count = 0; 
    }
    return first_char_position; // finds the position the word starts (going down). it gives the y coord so the row 
}





void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution, // so we can write into solution vector in the function
    std::vector<std::string>& notfound // so we can write into notfound vector in the function
){
    // set solution to have the same dimensions as grid but of ###
    int grid_horizontal_size = grid[0].size(), grid_verticle_size = grid.size();
    
    std::string tmp;
    

    for(int verticle = 0; verticle<grid_verticle_size; verticle++){
        std::stringstream ss;
        for(int horizontal = 0; horizontal<grid_horizontal_size; horizontal++){
            // ss is just a store place
            ss<< "#";
        }
        tmp = ss.str();
        solution.push_back(tmp);
        
    }

    // so this function will do everything.
    //1. will get the grid and search for the words
    //2. will input into solution the lines
    //3. leave the not found words

    //1. searches for each word and where it is in the position
    
    
    for(int i = 0; i<words.size(); i++){ // for each word in word
        // maybe use a function to find the words?
        // horizontal function for word[i]
        //verticle function for word[i]

        bool horizontal_found = false, verticle_found = false;
        int position_horizontal = -1, position_verticle =-1, horizontal_row =-1, verticle_col=-1; 
    // pos_horizontal is start position of word in the horizontal row, pos_verticle is start of word in the column (so the row coord)
    // horizontal row is the row which horizontal word is found (the index in grid), verticle col is the col which verticle word is found

        for(int j=0; j<grid.size(); j++){// for each word look in each index of grid to find
            // use find horizontal function, and use j for the index coord
            int result = find_horizontal(grid[j], words[i]); // and firstchar for the char coord
            if(result != -1){
                position_horizontal = result;
                horizontal_row = j; // so coord (horizontal_row,position horizontal) is (row, column)
                horizontal_found = true; 
            }

            // if both are -1 then no word found, if one is not -1 then a word is found in the grid!
        }
    
        // verticle may need to be here as we need the entire vector
        for (int k = 0; k< grid[0].size(); k++ ){ //start on word 0 then for each column k  word[0][k] then go down  
            int result= find_verticle(grid, words[i], k);
            if(result != -1){
                position_verticle = result; // this is the row the word is found
                verticle_col=k;  // coord is (position verticle, verticle col) = (row, column) 
                verticle_found = true;
            }
        }
//ok so now we have stored for wordi  where it is.

if(horizontal_found){
    for(int length_of_word = 0; length_of_word < words[i].size(); length_of_word++){
        solution[horizontal_row][position_horizontal+length_of_word] = words[i][length_of_word]; // keep moving along col and replace with next letter of word
    }

}
else if(verticle_found){
    for(int length_of_word = 0; length_of_word < words[i].size(); length_of_word++){
        solution[position_verticle+length_of_word][verticle_col] = words[i][length_of_word];
    }
}
else{ // set the word to unfound
    notfound.push_back(words[i]);
}


    }

    //
    // 3. leave unfound ones; use logic of -1 

}




int main(){ // coursework assumes grid is inputed straight into the code

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#", // expected solution and format
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"}; // this is the expected not found

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl; // so solution[0] would be #apple# so each line should already have the hashtags inside
    }// there is a new line each index

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl; // not found will just be mango, cinnamon
    }

}