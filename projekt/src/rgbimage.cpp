#include "rgbimage.h"
#include "color.h"
#include "assert.h"

RGBImage::RGBImage(unsigned int Width, unsigned int Height) : m_Width(Width), m_Height(Height)
{
    m_Image = new Color[Width * Height];
}

RGBImage::~RGBImage()
{
    delete[] m_Image;
}

void RGBImage::setPixelColor(unsigned int x, unsigned int y, const Color& c)
{
    if (x < m_Width && y < m_Height) {
        m_Image[y * m_Width + x] = c;
    }
}

const Color& RGBImage::getPixelColor(unsigned int x, unsigned int y) const
{
    static Color invalidColor;
    if (x < m_Width && y < m_Height) {
        return m_Image[y * m_Width + x];
    }
    return invalidColor;
}

unsigned int RGBImage::width() const
{
    return m_Width;
}
unsigned int RGBImage::height() const
{
    return m_Height;
}

unsigned char RGBImage::convertColorChannel(float f)
{
    if (f < 0.0f) {
        return 0;
    }
    if (f > 1.0f) {
        return 255;
    }
    return static_cast<unsigned char>(f * 255);
}

// https://stackoverflow.com/questions/2654480/writing-bmp-image-in-pure-c-c-without-other-libraries
// https://en.wikipedia.org/wiki/User:Evercat/Buddhabrot.c
bool RGBImage::saveToDisk(const char* Filename)
{
    FILE* outfile = fopen(Filename, "wb");
    if (!outfile) {
        std::cerr << "Failed to open the file for writing." << std::endl;
        return false;
    }

    int extrabytes;
    int paddedsize;
    int x, y, n;
    int red, green, blue;
    const int WIDTH = this->m_Width;
    const int HEIGHT = this->m_Height;

    extrabytes = 4 - ((WIDTH * 3) % 4);
    if (extrabytes == 4)
        extrabytes = 0;

    paddedsize = ((WIDTH * 3) + extrabytes) * HEIGHT;

    // Headers
    unsigned int headers[13];
    headers[0] = paddedsize + 54;      // bfSize (whole file size)
    headers[1] = 0;                    // bfReserved (both)
    headers[2] = 54;                   // bfOffbits
    headers[3] = 40;                   // biSize
    headers[4] = WIDTH;                // biWidth
    headers[5] = HEIGHT;               // biHeight
    headers[7] = 0;                    // biCompression
    headers[8] = paddedsize;           // biSizeImage
    headers[9] = 0;                    // biXPelsPerMeter
    headers[10] = 0;                   // biYPelsPerMeter
    headers[11] = 0;                   // biClrUsed
    headers[12] = 0;                   // biClrImportant

    // Headers begin
    fprintf(outfile, "BM");

    for (n = 0; n <= 5; n++)
    {
        fprintf(outfile, "%c", headers[n] & 0x000000FF);
        fprintf(outfile, "%c", (headers[n] & 0x0000FF00) >> 8);
        fprintf(outfile, "%c", (headers[n] & 0x00FF0000) >> 16);
        fprintf(outfile, "%c", (headers[n] & (unsigned int)0xFF000000) >> 24);
    }

    // These next 4 characters are for the biPlanes and biBitCount fields.
    fprintf(outfile, "%c", 1);
    fprintf(outfile, "%c", 0);
    fprintf(outfile, "%c", 24);
    fprintf(outfile, "%c", 0);

    for (n = 7; n <= 12; n++)
    {
        fprintf(outfile, "%c", headers[n] & 0x000000FF);
        fprintf(outfile, "%c", (headers[n] & 0x0000FF00) >> 8);
        fprintf(outfile, "%c", (headers[n] & 0x00FF0000) >> 16);
        fprintf(outfile, "%c", (headers[n] & (unsigned int)0xFF000000) >> 24);
    }

    // Headers done, now write the data
    for (y = HEIGHT - 1; y >= 0; y--)
    {
        for (x = 0; x < WIDTH; x++)
        {
            const Color& pixelColor = getPixelColor(x, y);
            red = convertColorChannel(pixelColor.R);
            green = convertColorChannel(pixelColor.G);
            blue = convertColorChannel(pixelColor.B);

            fprintf(outfile, "%c", blue);
            fprintf(outfile, "%c", green);
            fprintf(outfile, "%c", red);
        }

        // See above - BMP lines must be of lengths divisible by 4.
        if (extrabytes)
        {
            for (n = 1; n <= extrabytes; n++)
            {
                fprintf(outfile, "%c", 0);
            }
        }
    }

    fclose(outfile);
    return true;


}

RGBImage& RGBImage::SobelFilter(RGBImage& dst, const RGBImage& src, float factor) {
    assert(dst.m_Width == src.m_Width && dst.m_Height == src.m_Width);

    float  sobelOperator[3][3] = { {1.0f, 0.0f, -1.0f},
                     {2.0f, 0.0f, -2.0f},
                     {1.0f, 0.0f, -1.0f} };

    for (int x = 0; x < src.m_Width; x++)
    {
        for (int y = 0; y < src.m_Height; y++) {

            Color colorU;
            Color colorV;
            for (int j = 0; j < 3; j++) {
                for (int i = 0; i < 3; i++) {
                    colorU += src.getPixelColor(x - i - 1, y - j - 1) * sobelOperator[j][i];
                    colorV += src.getPixelColor(x - i - 1, y - j - 1) * sobelOperator[i][j];
                }
            }
            Color colorSobel;
            colorSobel.R = sqrt(pow(colorU.R, 2) + pow(colorV.R, 2));
            colorSobel.G = sqrt(pow(colorU.G, 2) + pow(colorV.G, 2));
            colorSobel.B = sqrt(pow(colorU.B, 2) + pow(colorV.B, 2));

            dst.setPixelColor(x, y, colorSobel * factor);

        }

    }
    return dst;
}


RGBImage& RGBImage::GaussFilter(RGBImage& dst, const RGBImage& src, float factor) {
    assert(dst.m_Width == src.m_Width && dst.m_Height == src.m_Height);

    // 11x1 Gauss-Kernel für stärkere Glättung
    float kernel[11] = { 0.001f, 0.008f, 0.034f, 0.090f, 0.167f, 0.200f, 0.167f, 0.090f, 0.034f, 0.008f, 0.001f };
    int kernelRadius = 5;

    RGBImage temp(src.m_Width, src.m_Height);

    // Horizontaler Pass
    for (unsigned int y = 0; y < src.m_Height; ++y) {
        for (unsigned int x = 0; x < src.m_Width; ++x) {
            Color result(0, 0, 0);
            for (int k = -kernelRadius; k <= kernelRadius; ++k) {
                int nx = x + k;
                if (nx >= 0 && nx < static_cast<int>(src.m_Width)) {
                    result += src.getPixelColor(nx, y) * kernel[k + kernelRadius];
                }
            }
            temp.setPixelColor(x, y, result);
        }
    }

    // Vertikaler Pass
    for (unsigned int y = 0; y < src.m_Height; ++y) {
        for (unsigned int x = 0; x < src.m_Width; ++x) {
            Color result(0, 0, 0);
            for (int k = -kernelRadius; k <= kernelRadius; ++k) {
                int ny = y + k;
                if (ny >= 0 && ny < static_cast<int>(src.m_Height)) {
                    result += temp.getPixelColor(x, ny) * kernel[k + kernelRadius];
                }
            }
            dst.setPixelColor(x, y, result * factor);
        }
    }

    // Re-Skalierung der Höhenwerte (Normalisierung)
    float minVal = 1.0f, maxVal = 0.0f;

    // Min/Max-Werte finden
    for (unsigned int y = 0; y < dst.m_Height; ++y) {
        for (unsigned int x = 0; x < dst.m_Width; ++x) {
            Color pixel = dst.getPixelColor(x, y);
            float gray = (pixel.R + pixel.G + pixel.B) / 3.0f;
            minVal = std::min(minVal, gray);
            maxVal = std::max(maxVal, gray);
        }
    }

    // Normalisierung der Pixelwerte
    float range = maxVal - minVal;
    if (range > 0.0f) {
        for (unsigned int y = 0; y < dst.m_Height; ++y) {
            for (unsigned int x = 0; x < dst.m_Width; ++x) {
                Color pixel = dst.getPixelColor(x, y);
                pixel.R = (pixel.R - minVal) / range;
                pixel.G = (pixel.G - minVal) / range;
                pixel.B = (pixel.B - minVal) / range;
                dst.setPixelColor(x, y, pixel);
            }
        }
    }

    return dst;
}





