#include<iostream>
#include<vector>
#include<array>
#include<fstream>
#include<algorithm>

// only change for second part was to flip the sign in my_operator 

struct{
    bool operator()(std::array<int, 2>& a, std::array<int, 2>& b) const{
        return a[1]<b[1];
    }
}
my_operator;

int main(){


    std::vector<std::array<int, 2>> input_vector;
    int single_entry;
    std::ifstream input_file("input.txt");
    bool found = false;
    while(input_file >> single_entry){
        found = false;
        for(int i= 0; i< input_vector.size(); i++){
            if (input_vector[i][0] == (int)single_entry){
                input_vector[i][1]++;
                found = true;
                break;
            }
        }
        if(!found){
            std::array new_array = {single_entry, 1};
            input_vector.push_back(new_array);
        }
    }

    std::sort(input_vector.begin(), input_vector.end(), my_operator);
    int result = 1;
    for(int i= 0; i< 3; i++){
        std::cout<<input_vector[i][0]<<std::endl;
        result *= input_vector[i][0];
    }
    std::cout<<result<<'\n';
    return 0;
}