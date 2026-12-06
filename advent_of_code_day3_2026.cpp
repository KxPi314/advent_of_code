#include<iostream>
#include<vector>
#include<string>
#include<fstream>

int count_growing_squares(const std::vector<std::vector<int>>& input, int x, int y){
    int count = 0;
    for(int size = 1; size<input.size()-y && size<input.size()-x; size++){
        if(input[y][x] + 
            input[y+size][x] + 
            input[y][x+size] + 
            input[y+size][x+size]
            == 4
        ){
            count++;
        }
    }
    return count;
}

int count_squares_with_rotation(const std::vector<std::vector<int>>& input, int x, int y){
    int count = 0;
    for(int size = 1; size<input.size()-y && size<input.size()-x; size++){
        for(int offset = 0; offset<size; offset++){
            if(input[y][x+offset] + 
                input[y+offset][x+size] + 
                input[y+size][x+size-offset] + 
                input[y+size-offset][x]
                == 4
            ){
                count++;
            }
        }
    }
    return count;
}



int main(){
    std::ifstream input_stream("input.txt");

    std::vector<std::vector<int>> input_vector;

    int col = 0;
    std::vector<int> row;
    std::string line = "";
    while(input_stream>>line){
        for(const char& x : line){ 
            row.push_back(x == '#' ? 1 : 0 );
        }
        input_vector.push_back(row);
        row.clear();
    }
    int part1_counter = 0;
    int part2_counter = 0;
    for(int i = 0; i<input_vector.size()-1; i++){
        for(int j = 0; j<input_vector[0].size()-1; j++){
                part1_counter += count_growing_squares(input_vector, j, i); 
                part2_counter += count_squares_with_rotation(input_vector, j, i); 
            }
    }
    std::cout<<part1_counter<<'\n';
    std::cout<<part2_counter<<'\n';
    return 0; 
}