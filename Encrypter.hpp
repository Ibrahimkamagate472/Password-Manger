#include <iostream>
#include <string>
#include <fstream>
#include <vector>

#ifndef ENCRYPTER_H
#define ENCRYPTER_H

class Encrypter{
    private:
        std::string key = "Secret123";
        /**
         * @brief Function is the helper function forencryptFile
         *  encrypts the file line by line 
         * 
         * @param const reference to each line in the file
         * 
         * @return the new line encrypted
         */
        std::string encryptBlock(const std::string& block); 

    public:
        /**
         * @brief Function is the main function to encrpty the file
         * 
         * @param const reference to the file name that we will be encrypting 
         * 
         */
        void encryptFile(const std::string& file_name_);
};
#endif
