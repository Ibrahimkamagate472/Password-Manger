#include "Encrypter.hpp"


/**
 * @brief Function encrypts the file line by line 
 * 
 * @param const reference to each line in the file
 * 
 * @return the new line encrypted
 */
std::string Encrypter::encryptBlock(const std::string& block){
    //stored each line encrypted
    std::string encrypted = block;

    //the acutal encryption
    //look through each char and uses xor cypher
    for(size_t i = 0; i < block.size(); i++){
        /*key[i % key.size() picks a char from the key then go down the list
        the xor comapres the two char's in binary
        when the bits are different then it will be 1 otherwise it would be 0
        that binary number is convert to ascii a
        */
        encrypted[i] = block[i] ^ key[i % key.size()];
    }
    
    //returns the encrypted stings 
    return encrypted;
}

/**
 * 
 * 
 * @param const reference to the name of the file to encrypt
 * @param
 */
void Encrypter::encryptFile(const std::string& file_name_){

    //open the file to encrypt 
    std::ifstream file_(file_name_);
    if(!file_.is_open()){
        std::cout << "There was an error encrypting your data\n"; 
    }

    //create a temp file that holds the encryption
    std::ofstream temp_file_("temp.txt");
    if(!temp_file_.is_open()){
        std::cout << "There was an error an file.\n";
    }


    std::string line_;
    
    //goes throught each line and send it to get encrpyted
    while(std::getline(file_, line_)){
        temp_file_ << encryptBlock(line_) << "\n ";
    }

    //delete the orginal
    std::remove(file_name_.c_str());
    //renames the name to the orgial file name
    std::rename("temp.txt", file_name_.c_str());
    
}