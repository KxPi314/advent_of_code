#include<iostream>
#include<vector>
#include<string>

int command_to_num(char char_command){
    switch(char_command){
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default : 
            return -1;
    }
}

int part1(std::string input){
    int command = 0;
    int total_distance = 0;
    int current_location = 0;

    for(int i = 0; i<input.size(); i++){
        command = command_to_num(input[i]);
        int jump = command - current_location;
        if(command > current_location){
            int jump = command - current_location;
            total_distance += jump;
        }
        else
            total_distance += 6+jump;
        current_location = command;
    }

    return total_distance;
}

int part2(std::string input){
    int total_distance = 0;
    std::vector<int> commands_counter(6, 0); //r;v;b;g;y;o
    for(int i = 0; i<input.size(); i++){
        switch(input[i]){
            case 'r':
                commands_counter[0]++;
                break;
            case 'v':
                commands_counter[1]++;
                break;
            case 'b':
                commands_counter[2]++;
                break;
            case 'g':
                commands_counter[3]++;
                break;
            case 'y':
                commands_counter[4]++;
                break;
            case 'o':
                commands_counter[5]++;
                break;
            default : 
                return -1;
        }
    }

    int skip = 0;
    for(const int& command_appearances : commands_counter){
        if(command_appearances == 0){
            skip++;
            continue;
        }
        total_distance += (command_appearances)*6-skip;
        skip = 1;
    }
    return total_distance;
}

int main(){
    std::string input = "";
    std::cin>>input;
    std::cout<<"Part 1 output: "<<part1(input)<<"\n";
    std::cout<<"Part 2 output: "<<part2(input)<<"\n";
    return 0;
}