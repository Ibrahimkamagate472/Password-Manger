#include "Decrypter.hpp"
#include <fstream>
#include <iostream>


/**
 * @brief Function is a helper function decrypt string 
 * 
 * @param const reference to the string that will be decrypter
 * 
 * @return a string that has been decrypted
 */
std::string Decrypter::decrypterBlock(const std::string& block){
    //store the file data that we will be decrypting
    std::string decrypted = block;

    //loop throught the lenght of the line and use xor operator to decode it 
    for (size_t i = 0; i < block.size(); i++) {
        decrypted[i] = block[i] ^ key[i % key.size()];
    }

    return decrypted;
}


/**
 * @brief Function receives a file that will be decrypted
 * 
 * @param const reference to the name of the file that is encrypted
 */
void Decrypter::decrypterFile(const std::string& file_name_) {
    //opend the files in binary mode
    std::ifstream file(file_name_, std::ios::binary);
    std::ofstream temp("temp.txt", std::ios::binary);

    //double check the file and the temp file is open
    if (!file.is_open()) {
        std::cout << "Error opening file to decrypt.\n";
        return;
    }

    if (!temp.is_open()) {
        std::cout << "Error creating temp file.\n";
        return;
    }

    std::string content((std::istreambuf_iterator<char>(file)), {});

    //calls the decrypter function
    temp << decrypterBlock(content);

    //closes file and delete the the orginal file 
    file.close();
    temp.close();

    std::remove(file_name_.c_str());
    std::rename("temp.txt", file_name_.c_str());
}
