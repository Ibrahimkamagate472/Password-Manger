#include <iostream>
#include <string>
#include <fstream>
#include <vector>

#ifndef ENCRYPTER_H
#define ENCRYPTER_H

class Encrypter{
    private:
        std::string key = "start";
        /**
         * @brief Function encrypts the file line by line 
         * 
         * @param const reference to each line in the file
         * 
         * @return the new line encrypted
         */
        std::string encryptBlock(const std::string& block); 

    public:
        /**
         * 
         * 
         * @param
         * @param
         */
        void encryptFile(const std::string& file_name_);
};
#endif
