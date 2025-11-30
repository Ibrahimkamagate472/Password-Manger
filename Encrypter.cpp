#include "Encrypter.hpp"
#include <fstream>
#include <iostream>

/**
 * @brief Function is the helper function forencryptFile
 *  encrypts the file line by line 
 * 
 * @param const reference to each line in the file
 * 
 * @return the new line encrypted
 */
std::string Encrypter::encryptBlock(const std::string& block) {
    //stores the file data the we will encryot
    std::string encrypted = block;

    //go throught each char and use the xor operator to encrrypt 
    for (size_t i = 0; i < block.size(); i++) {
        encrypted[i] = block[i] ^ key[i % key.size()];
    }
    return encrypted;
}

/**
 * @brief Function is the main function to encrpty the file
 * 
 * @param const reference to the file name that we will be encrypting 
 * 
 */
void Encrypter::encryptFile(const std::string& file_name_) {
    //open files in binary mode
    std::ifstream file(file_name_, std::ios::binary);
    std::ofstream temp("temp.txt", std::ios::binary);
    //double check and make sure both files are open 
    if (!file.is_open()) {
        std::cout << "Error opening file to encrypt.\n";
        return;
    }
    if (!temp.is_open()) {
        std::cout << "Error creating temp file.\n";
        return;
    }

    std::string content((std::istreambuf_iterator<char>(file)), {});
    
    temp << encryptBlock(content);

    file.close();
    temp.close();
    std::remove(file_name_.c_str());
    std::rename("temp.txt", file_name_.c_str());
}
