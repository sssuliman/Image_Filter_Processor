/*
main.cpp
CSPB 1300 Image Processing Application

PLEASE FILL OUT THIS SECTION PRIOR TO SUBMISSION

- Your name:
    <Sarah Suliman>

- All project requirements fully met? (YES or NO):
    <Yes>

- If no, please explain what you could not get to work:
    <N/A>

- Did you do any optional enhancements? If so, please explain:
    <Yes, I added Process 11 that takes the image and make it black and red insted or black and white. >
*/

#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>

using namespace std;

//***************************************************************************************************//
//                                DO NOT MODIFY THE SECTION BELOW                                    //
//***************************************************************************************************//

// Pixel structure
struct Pixel
{
    // Red, green, blue color values
    int red;
    int green;
    int blue;
};

/**
 * Gets an integer from a binary stream.
 * Helper function for read_image()
 * @param stream the stream
 * @param offset the offset at which to read the integer
 * @param bytes  the number of bytes to read
 * @return the integer starting at the given offset
 */ 
int get_int(fstream& stream, int offset, int bytes)
{
    stream.seekg(offset);
    int result = 0;
    int base = 1;
    for (int i = 0; i < bytes; i++)
    {   
        result = result + stream.get() * base;
        base = base * 256;
    }
    return result;
}

/**
 * Reads the BMP image specified and returns the resulting image as a vector
 * @param filename BMP image filename
 * @return the image as a vector of vector of Pixels
 */
vector<vector<Pixel>> read_image(string filename)
{
    // Open the binary file
    fstream stream;
    stream.open(filename, ios::in | ios::binary);

    // Get the image properties
    int file_size = get_int(stream, 2, 4);
    int start = get_int(stream, 10, 4);
    int width = get_int(stream, 18, 4);
    int height = get_int(stream, 22, 4);
    int bits_per_pixel = get_int(stream, 28, 2);

    // Scan lines must occupy multiples of four bytes
    int scanline_size = width * (bits_per_pixel / 8);
    int padding = 0;
    if (scanline_size % 4 != 0)
    {
        padding = 4 - scanline_size % 4;
    }

    // Return empty vector if this is not a valid image
    if (file_size != start + (scanline_size + padding) * height)
    {
        return {};
    }

    // Create a vector the size of the input image
    vector<vector<Pixel>> image(height, vector<Pixel> (width));

    int pos = start;
    // For each row, starting from the last row to the first
    // Note: BMP files store pixels from bottom to top
    for (int i = height - 1; i >= 0; i--)
    {
        // For each column
        for (int j = 0; j < width; j++)
        {
            // Go to the pixel position
            stream.seekg(pos);

            // Save the pixel values to the image vector
            // Note: BMP files store pixels in blue, green, red order
            image[i][j].blue = stream.get();
            image[i][j].green = stream.get();
            image[i][j].red = stream.get();

            // We are ignoring the alpha channel if there is one

            // Advance the position to the next pixel
            pos = pos + (bits_per_pixel / 8);
        }

        // Skip the padding at the end of each row
        stream.seekg(padding, ios::cur);
        pos = pos + padding;
    }

    // Close the stream and return the image vector
    stream.close();
    return image;
}

/**
 * Sets a value to the char array starting at the offset using the size
 * specified by the bytes.
 * This is a helper function for write_image()
 * @param arr    Array to set values for
 * @param offset Starting index offset
 * @param bytes  Number of bytes to set
 * @param value  Value to set
 * @return nothing
 */
void set_bytes(unsigned char arr[], int offset, int bytes, int value)
{
    for (int i = 0; i < bytes; i++)
    {
        arr[offset+i] = (unsigned char)(value>>(i*8));
    }
}

/**
 * Write the input image to a BMP file name specified
 * @param filename The BMP file name to save the image to
 * @param image    The input image to save
 * @return True if successful and false otherwise
 */
bool write_image(string filename, const vector<vector<Pixel>>& image)
{
    // Get the image width and height in pixels
    int width_pixels = image[0].size();
    int height_pixels = image.size();

    // Calculate the width in bytes incorporating padding (4 byte alignment)
    int width_bytes = width_pixels * 3;
    int padding_bytes = 0;
    padding_bytes = (4 - width_bytes % 4) % 4;
    width_bytes = width_bytes + padding_bytes;

    // Pixel array size in bytes, including padding
    int array_bytes = width_bytes * height_pixels;

    // Open a file stream for writing to a binary file
    fstream stream;
    stream.open(filename, ios::out | ios::binary);

    // If there was a problem opening the file, return false
    if (!stream.is_open())
    {
        return false;
    }

    // Create the BMP and DIB Headers
    const int BMP_HEADER_SIZE = 14;
    const int DIB_HEADER_SIZE = 40;
    unsigned char bmp_header[BMP_HEADER_SIZE] = {0};
    unsigned char dib_header[DIB_HEADER_SIZE] = {0};

    // BMP Header
    set_bytes(bmp_header,  0, 1, 'B');              // ID field
    set_bytes(bmp_header,  1, 1, 'M');              // ID field
    set_bytes(bmp_header,  2, 4, BMP_HEADER_SIZE+DIB_HEADER_SIZE+array_bytes); // Size of BMP file
    set_bytes(bmp_header,  6, 2, 0);                // Reserved
    set_bytes(bmp_header,  8, 2, 0);                // Reserved
    set_bytes(bmp_header, 10, 4, BMP_HEADER_SIZE+DIB_HEADER_SIZE); // Pixel array offset

    // DIB Header
    set_bytes(dib_header,  0, 4, DIB_HEADER_SIZE);  // DIB header size
    set_bytes(dib_header,  4, 4, width_pixels);     // Width of bitmap in pixels
    set_bytes(dib_header,  8, 4, height_pixels);    // Height of bitmap in pixels
    set_bytes(dib_header, 12, 2, 1);                // Number of color planes
    set_bytes(dib_header, 14, 2, 24);               // Number of bits per pixel
    set_bytes(dib_header, 16, 4, 0);                // Compression method (0=BI_RGB)
    set_bytes(dib_header, 20, 4, array_bytes);      // Size of raw bitmap data (including padding)                     
    set_bytes(dib_header, 24, 4, 2835);             // Print resolution of image (2835 pixels/meter)
    set_bytes(dib_header, 28, 4, 2835);             // Print resolution of image (2835 pixels/meter)
    set_bytes(dib_header, 32, 4, 0);                // Number of colors in palette
    set_bytes(dib_header, 36, 4, 0);                // Number of important colors

    // Write the BMP and DIB Headers to the file
    stream.write((char*)bmp_header, sizeof(bmp_header));
    stream.write((char*)dib_header, sizeof(dib_header));

    // Initialize pixel and padding
    unsigned char pixel[3] = {0};
    unsigned char padding[3] = {0};

    // Pixel Array (Left to right, bottom to top, with padding)
    for (int h = height_pixels - 1; h >= 0; h--)
    {
        for (int w = 0; w < width_pixels; w++)
        {
            // Write the pixel (Blue, Green, Red)
            pixel[0] = image[h][w].blue;
            pixel[1] = image[h][w].green;
            pixel[2] = image[h][w].red;
            stream.write((char*)pixel, 3);
        }
        // Write the padding bytes
        stream.write((char *)padding, padding_bytes);
    }

    // Close the stream and return true
    stream.close();
    return true;
}

//***************************************************************************************************//
//                                DO NOT MODIFY THE SECTION ABOVE                                    //
//***************************************************************************************************//


//
// Process 1 - Vignette
//
vector<vector<Pixel>> process_1(const vector<vector<Pixel>>& img)
{
    int height = img.size();
    int width = img[0].size();
    double scaling_factor, distance;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            distance = sqrt(pow(col - width/2,2)+ pow(row - height/2,2));
            scaling_factor = (height - distance)/height;
            newimg[row][col].red = img[row][col].red*scaling_factor;
            newimg[row][col].green = img[row][col].green*scaling_factor;
            newimg[row][col].blue = img[row][col].blue*scaling_factor;
        } 
    }
    return newimg;
}

//
// Process 2 - Clarendon
//
vector<vector<Pixel>> process_2(const vector<vector<Pixel>>& img, double scaling_factor)
{
    int height = img.size();
    int width = img[0].size();
    double average_value;
    int red_value, green_value, blue_value, newred, newgreen, newblue;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            red_value = img[row][col].red;
            green_value = img[row][col].green;
            blue_value = img[row][col].blue;
            average_value = (red_value + green_value + blue_value)/3;
            if (average_value >= 170)
            {
                newred = 255 - (255 - red_value)*scaling_factor;
                newgreen = 255 - (255 - green_value)*scaling_factor;
                newblue = 255 - (255 - blue_value)*scaling_factor;
            }
            else if (average_value <90)
            {
                newred = red_value*scaling_factor;
                newgreen = green_value*scaling_factor;
                newblue = blue_value*scaling_factor;
            }
            else
            {
                newred = red_value;
                newgreen = green_value;
                newblue =  blue_value;
            }
            newimg[row][col].red = newred;
            newimg[row][col].green = newgreen;
            newimg[row][col].blue = newblue;
        }
    }
    return newimg;
}

//
// Process 3 - Grayscale
//
vector<vector<Pixel>> process_3(const vector<vector<Pixel>>& img)
{
    int height = img.size();
    int width = img[0].size();
    double gray_value;
    int red_value, green_value, blue_value,newred, newgreen, newblue;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            red_value = img[row][col].red;
            green_value = img[row][col].green;
            blue_value = img[row][col].blue;
            gray_value = (red_value + green_value + blue_value)/3;
            newred = gray_value;
            newgreen = gray_value;
            newblue =  gray_value;
            newimg[row][col].red = newred;
            newimg[row][col].green = newgreen;
            newimg[row][col].blue = newblue;
        }
    }
    return newimg;
}

//
// Process 4 - Rotate by 90 degrees clockwise
//
vector<vector<Pixel>> process_4(const vector<vector<Pixel>>& img)
{
    int height = img.size();
    int width = img[0].size();
    vector<vector<Pixel>> newimg(width, vector<Pixel> (height));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            newimg[col][(height-1)-row] = img[row][col];;
        }
    }
    return newimg;
}

//
// Process 5 - Rotate by 90 degrees clockwise multiple times
//
vector<vector<Pixel>> process_5(const vector<vector<Pixel>>& img, int number)
{
    int angle = number*90;
    vector<vector<Pixel>> newimg;
    if (angle%90 != 0)
    {
        cout << "angle must be a multiple of 90 degrees.";
    } 
    else if (angle%360 == 0)
    {
        return img;
    }
    else if (angle%360 == 90)
    {
        newimg = process_4(img);
        return newimg;
    }
    else if (angle%360 == 180)
    {
        newimg = process_4(process_4(img));
        return newimg;
    }
    else
    {
        newimg = process_4(process_4(process_4(img)));
        return newimg;
    }
    return {};
}

//
// Process 6 - Enlarge
//
vector<vector<Pixel>> process_6(const vector<vector<Pixel>>& img, int x_scale, int y_scale)
{
    int height = img.size();
    int width = img[0].size();
    vector<vector<Pixel>> newimg(height*y_scale, vector<Pixel> (width*x_scale));
    
    for (int row = 0; row < height*y_scale; row++)
    {
        for (int col = 0; col < width*x_scale; col++)
        {
            newimg[row][col] = img[(int)row/y_scale][(int)col/x_scale];
        }
    }
    return newimg;
}

//
// Process 7 - High contrast
//
vector<vector<Pixel>> process_7(const vector<vector<Pixel>>& img)
{
    int height = img.size();
    int width = img[0].size();
    double gray_value;
    int red_value, green_value, blue_value, newred, newgreen, newblue;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            red_value = img[row][col].red;
            green_value = img[row][col].green;
            blue_value = img[row][col].blue;
            
            gray_value = (red_value + green_value + blue_value)/3;
            
            if (gray_value >= 255/2)
            {
          newred = 255;
          newgreen = 255;
          newblue = 255;
            } 
            else 
            {
                newred = 0;
                newgreen = 0;
                newblue = 0;
            }
            
            newimg[row][col].red = newred;
            newimg[row][col].green = newgreen;
            newimg[row][col].blue = newblue;
        }
    }
    return newimg;
}

//
// Process 8 - Lightening
//
vector<vector<Pixel>> process_8(const vector<vector<Pixel>>& img, double scaling_factor)
{
    int height = img.size();
    int width = img[0].size();
    int red_value, green_value, blue_value, newred, newgreen, newblue;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            red_value = img[row][col].red;
            green_value = img[row][col].green;
            blue_value = img[row][col].blue;
            
            newred = (int)255 - (255 - red_value)*scaling_factor;
            newgreen = (int)255 - (255 - green_value)*scaling_factor;
            newblue = (int)255 - (255 - blue_value)*scaling_factor;
            
            newimg[row][col].red = newred;
            newimg[row][col].green = newgreen;
            newimg[row][col].blue = newblue;
        }
    }
    return newimg;
}

//
// Process 9 - Darkening
//
vector<vector<Pixel>> process_9(const vector<vector<Pixel>>& img, double scaling_factor)
{
    int height = img.size();
    int width = img[0].size();
    int red_value, green_value, blue_value, newred, newgreen, newblue;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            red_value = img[row][col].red;
            green_value = img[row][col].green;
            blue_value = img[row][col].blue;
            
            newred = (int)red_value*scaling_factor;
            newgreen = (int)green_value*scaling_factor;
            newblue = (int)blue_value*scaling_factor;
            
            newimg[row][col].red = newred;
            newimg[row][col].green = newgreen;
            newimg[row][col].blue = newblue;
        }
    }
    return newimg;
}

//
// Process 10 - BWRGB
//
vector<vector<Pixel>> process_10(const vector<vector<Pixel>>& img)
{
    int height = img.size();
    int width = img[0].size();
    int red_value, green_value, blue_value, newred, newgreen, newblue, max_color;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            red_value = img[row][col].red;
            green_value = img[row][col].green;
            blue_value = img[row][col].blue;
            int max1 = std::max(red_value, blue_value);
            int max_color = std::max(max1, green_value);
            
            if ((red_value + green_value + blue_value) >= 550)
            {
                newred = 255;
                newgreen = 255;
                newblue = 255;
            }
            else if ((red_value + green_value + blue_value) <= 150)
            {
                newred = 0;
                newgreen = 0;
                newblue = 0;
            } 
            else if (max_color == red_value)
            {
                newred = 255;
                newgreen = 0;
                newblue = 0;
            }
            else if (max_color == green_value)
            {
                newred = 0;
                newgreen = 255;
                newblue = 0;
            }
            else
            {
                newred = 0;
                newgreen = 0;
                newblue = 255;
            }
            
            newimg[row][col].red = newred;
            newimg[row][col].green = newgreen;
            newimg[row][col].blue = newblue;
        }
    }
    return newimg;
}

//
// Process 11 - Black Red
//
vector<vector<Pixel>> process_11(const vector<vector<Pixel>>& img)
{
    int height = img.size();
    int width = img[0].size();
    int red_value, green_value, blue_value, newred, newgreen, newblue, max_color;
    vector<vector<Pixel>> newimg(height, vector<Pixel> (width));
    
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            red_value = img[row][col].red;
            green_value = img[row][col].green;
            blue_value = img[row][col].blue;
            int max1 = std::max(red_value, blue_value);
            int max_color = std::max(max1, green_value);
            
            if ((red_value + green_value + blue_value) >= 1000)
            {
                newred = 255;
                newgreen = 255;
                newblue = 255;
            }
            else if ((red_value + green_value + blue_value) <= 300)
            {
                newred = 0;
                newgreen = 0;
                newblue = 0;
            } 
            else if (max_color == red_value)
            {
                newred = 255;
                newgreen = 0;
                newblue = 0;
            }
            else if (max_color == green_value)
            {
                newred = 255;
                newgreen = 0;
                newblue = 0;
            }
            else
            {
                newred = 255;
                newgreen = 0;
                newblue = 0;
            }
            
            newimg[row][col].red = newred;
            newimg[row][col].green = newgreen;
            newimg[row][col].blue = newblue;
        }
    }
    return newimg;
}

int main()
{
    int process, number, x_scale, y_scale;
    double scaling_factor;
    string filename, new_filename, success_msg, error_msg;
    vector<vector<Pixel>> new_image;
    
    cout << "CSPB 1300 Image Processing Application" << endl;
    cout << "Enter input BMP filename: ";
    cin >> filename;
    cout << endl;
    vector<vector<Pixel>> image = read_image(filename); //to read input file

    cout << " IMAGE PROCESSING MENU" << endl;
    cout << " 0) Change image (current: sample.bmp)" << endl;
    cout << " 1) Vignette" << endl;
    cout << " 2) Clarendon" << endl;
    cout << " 3) Grayscale" << endl;
    cout << " 4) Rotate 90 degrees" << endl;
    cout << " 5) Rotate multiple 90 degrees)" << endl;
    cout << " 6) Enlarge" << endl;
    cout << " 7) High contrast" << endl;
    cout << " 8) Lighten" << endl;
    cout << " 9) Darken" << endl;
    cout << " 10) Black, white, red, green, blue" << endl;
    cout << " 11) Black Red" << endl << endl;  
    
    bool done = false; //boolean for while loop
    
    //Iterate the image processing menu until the user hits 'Q'
    while (!done)
    {
        bool error = false;
        cout << "Enter menu selection (Q to quit):";
        cin  >>  process;
        cout << endl;
        
        
        if (cin.fail())
        {
            done = true;
        }
        else
        { // if user enters 0, a new input file will be needed for the other operations
            if (process==0)
            {
                cout << "change image selected" << endl;
                cout << "Enter new input BMP filename: ";
                cin >> filename; // enter a new input file
                vector<vector<Pixel>> image = read_image(filename); //to read input file
                cout << "Successfully changed input image!" << endl << endl;
            }
            
            else
            {
                if (process==1)
                {
                    cout << "Vignette selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    new_image = process_1(image);
                    success_msg = "Successfully applied vignette!"; // a success message will be printed
                    } 
                else if (process==2)
                {
                    cout << "Clarendon selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    cout << "Enter scaling factor: ";
                    cin >> scaling_factor;
                    new_image = process_2(image, scaling_factor);
                    success_msg = "Successfully applied clarendon!";
                }
                else if (process==3)
                {
                    cout << "Grayscale selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    new_image = process_3(image);
                    success_msg = "Successfully applied grayscale!";
                }
                else if (process==4)
                {
                    cout << "Rotate 90 degrees selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    new_image = process_4(image);
                    success_msg = "Successfully applied 90 degree rotation!";
                } 
                else if (process==5)
                {
                    cout << "Rotate multiple 90 degrees selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    cout << "Enter number of 90 degree rotations: ";
                    cin >> number;
                    new_image = process_5(image, number);
                    success_msg = "Successfully applied multiple 90 degree rotations!";
                }
                else if (process==6)
                {
                    cout << "Enlarge selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    cout << "Enter X scale: ";
                    cin >> x_scale;
                    cout << "Enter Y scale: ";
                    cin >> y_scale;
                    new_image = process_6(image, x_scale, y_scale);
                    success_msg = "Successfully enlarged!";
                }
                else if (process==7)
                {
                    cout << "High contrast selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    new_image = process_7(image);
                    success_msg = "Successfully applied high contrast!";
                }
                else if (process==8)
                {
                    cout << "Lighten selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    cout << "Enter scaling factor: ";
                    cin >> scaling_factor;
                    new_image = process_8(image, scaling_factor);
                    success_msg = "Successfully ligthened!";
                }
                else if (process==9)
                {
                    cout << "Darken selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    cout << "Enter scaling factor: ";
                    cin >> scaling_factor;
                    new_image = process_9(image, scaling_factor);
                    success_msg = "Successfully darkened!";
                }
                else if (process==10)
                {
                    cout << "Black, white, red, green, blue selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    new_image = process_10(image);
                    success_msg = "Successfully applied black, white, red, green, blue filter!";
                }
                else if (process==11)
                {
                    cout << "Black Red selected" << endl;
                    cout << "Enter output BMP filename: ";
                    cin >> new_filename;
                    new_image = process_11(image);
                    success_msg = "Successfully applied Black Red filter!";
                }
                else
                {
                    error = true; //if user mistakenly enters process number outside the range 0-11
                }
                error_msg = "Incorrect process number! Try again!";
                if (!error)
                { //write output image for process 1-11
                    bool success = write_image(new_filename, new_image);
                    if (success)
                    {
                        cout << success_msg << endl << endl;
                    } 
                    else
                    {
                        cout << "Process Failed! Try again!" << endl << endl;
                    }
                } 
                else
                { // error message for incorrect process numbers
                    cout << error_msg << endl << endl;
                }
            }
            // display the menu for the next iteration
            cout << " IMAGE PROCESSING MENU" << endl;
            cout << " 0) Change image (current: sample.bmp)" << endl;
            cout << " 1) Vignette" << endl;
            cout << " 2) Clarendon" << endl;
            cout << " 3) Grayscale" << endl;
            cout << " 4) Rotate 90 degrees" << endl;
            cout << " 5) Rotate multiple 90 degrees)" << endl;
            cout << " 6) Enlarge" << endl;
            cout << " 7) High contrast" << endl;
            cout << " 8) Lighten" << endl;
            cout << " 9) Darken" << endl;
            cout << " 10) Black, white, red, green, blue" << endl;
            cout << " 11) Black Red" << endl << endl;  
        }
    }
    // User hits Q to exit
    cout << "Thank you for using my program!"<< endl;
    cout << "Quitting..." << endl <<endl;
    
    return 0;
}