#include<iostream>
#include<vector>
#include<fstream>
#include<string>

int get_min_commands_num(std::string barcode){
    if(barcode.empty())
        return 1;
    
    for(int win_size = 1; win_size<=barcode.size(); win_size++){
        bool error = false;
        std::string commands = barcode.substr(0,win_size);

        for(int win_pos = 0; win_pos<barcode.size() && !error; win_pos+=win_size){

            for(int idx = 0; idx<win_size && !error; idx++){
                if(win_pos+idx >= barcode.size()){
                    return win_size;
                }
                
                char& com = commands[idx];
                char& bar = barcode[win_pos+idx];
                if(com == '?')
                    com = bar;
                else if(com != bar && bar!= '?'){
                    error = true;
                }
            }
        }
        if (!error) {
            return win_size;
        }
    }
    return barcode.size();
}

std::string cut_redundant_marks(std::string barcode){
    size_t first = barcode.find_first_not_of('?');
    size_t last = barcode.find_last_of("rgbovy");

    if (first != std::string::npos && last != std::string::npos && first <= last) {
        return barcode.substr(first, last - first + 1);
    } else {
        return "";
    }
}

int main(){
    std::ifstream input_stream("input.txt");
    std::vector<std::string> input_vector;
    std::string line;
    std::string part2_input = "";
    while(std::getline(input_stream, line)){
        part2_input.append(line);
        input_vector.push_back(cut_redundant_marks(line));
    }

    int total_commands_needed = 0;
    
    for(const std::string barcode : input_vector){
        total_commands_needed += get_min_commands_num(barcode);
    }

    part2_input = cut_redundant_marks(part2_input);
    std::cout<<"part 1: "<<total_commands_needed<<"\npart 2: "<<get_min_commands_num(part2_input);
    return 0;
}