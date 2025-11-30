#include <iostream>
#include <string>
#include <fstream>

#ifndef DECRYPTER_H
#define DECRYPTER_H

class Decrypter{

    private:
        std::string key = "Secret123";
        /**
         * @brief Function is a helper function decrypt string 
         * 
         * @param const reference to the string that will be decrypter
         * 
         * @return a string that has been decrypted
         */
        std::string decrypterBlock(const std::string& d_block_);


    public:
        /**
         * @brief Function receives a file that will be decrypted
         * 
         * @param const reference to the name of the file that is encrypted
         */
        void decrypterFile(const std::string& file_name_);

};
#endif
