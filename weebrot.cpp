#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <vector>
#include <cstdint>
#include "stb_image_write.h"
#include <random>


//struct for img size
struct size{
    int width,height;
};
// struct for background color and pixel buffor
struct rgb{
    uint8_t red,green,blue;
};

struct generate {
    // rng seed 
    std::mt19937 rng{std::random_device{}()};
    // zoom for axes
    std::uniform_real_distribution<float> span{0.1f,2.0f};
    // view center generator
    std::uniform_real_distribution<float> center_x{-1.4f,0.2f};
    std::uniform_real_distribution<float> center_y{-1,1};
};
// check if point fits in n
int escape(float real,float imag)
{
    float zr = 0;
    float zi = 0;
    float tmp;
    for(int i=0;i<100;i++)
    { 
        if(((zr*zr)+(zi*zi))>4) return i;
        tmp = zr;
        zr = ((tmp*tmp)-(zi*zi)+real);
        zi = 2*tmp*zi + imag;

    }
    return 100;
}

int main(int argc, char *argv[]){
    generate gen;
    // colors
    rgb bg{20,20,20};
    std::vector<rgb> fg ={{235,235,235},{160,160,160},{90,90,90}};
    // image size
    size size{1920,1080};
    std::vector<rgb> img((size.width*size.height),bg);
    // variables for fractal

    float span = gen.span(gen.rng);
    float center_x = gen.center_x(gen.rng);
    float center_y = gen.center_y(gen.rng);
    
    float step = span/size.width;
    float start_x = center_x-span/2;
    float start_y = center_y-step*size.height/2;
    for(int y=0;y<size.height;y++)
    {
        for(int x=0;x<size.width;x++)
        {
            float c_real = start_x+x*step;
            float c_imag = start_y+y*step;
            int n = escape(c_real,c_imag);
            int idx = y*size.width+x;
            if(n==100) img[idx]=bg;
            else img[idx]=fg[n%fg.size()];
        }
    }
    std::string name;
    if(argc>1) name = argv[1];
    else name = "output.png";
    stbi_write_png(name.c_str(),size.width, size.height,3,img.data(),sizeof(rgb)*size.width);
    return 0;
}
