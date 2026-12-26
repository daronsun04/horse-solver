/*png decoder that will take the general formatting of a png and decode it into 
an image our program can use (defined in the image class)
*/
#pragma once
#include "../image/image.h"

class png_decoder {
    public:
        // png_decoder();

    private:
        image decode_png(); //will likely decode the png and load it in
};

