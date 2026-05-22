#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <iomanip>

using namespace std;

class Image {
public:
    Image(string filename) {
        // Load the image from the file
    }

    int getWidth() {
        // Return the width of the image
    }

    int getHeight() {
        // Return the height of the image
    }

    vector<vector<int>> getPixel(int x, int y) {
        // Return the pixel value at the given coordinates
    }

    void setPixel(int x, int y, vector<int> pixel) {
        // Set the pixel value at the given coordinates
    }

    void draw(ImageWin* win) {
        // Draw the image on the given window
    }
};

class ImageWin {
public:
    ImageWin(int width, int height) {
        // Create a new window with the given width and height
    }
};

int main() {
    // Load the images
    Image img1("1.bmp");
    Image img2("2.bmp");

    // Get the height and width of the first image
    int width = img1.getWidth();
    int height = img1.getHeight();

    // Iterate over the image pixels
    for (int row = 0; row < height / 2; row++) {
        for (int col = 0; col < width; col++) {
            // Replace the top half of img1 with the top half of img2
            vector<int> p = img2.getPixel(col, row);
            img1.setPixel(col, row, p);
        }
    }

    // Create window and display the merged image
    ImageWin win(width, height);
    img1.draw(&win);

    return 0;
}