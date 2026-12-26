/*png decoder that will take the general formatting of a png and decode it into 
an image our program can use (defined in the image class)
*/
#pragma once
#include "../image/image.h"
#include <string>

class png_decoder {
    public:
        png_decoder();

        image decode_png(const std::string& path); //will likely decode the png and load it in
    private:
        //function to read the names and get data length
        //need a helper function to see how long the data is in a png   
};

