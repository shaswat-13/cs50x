#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int sum;
    int average;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // calculating the average of the initial r, g, b values  of the individual pixels
            // and setting the average value as the new r, g, b values
            sum = (image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue);
            average = round((float) sum / 3);
            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtBlue = average;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // creating integers that will store the sepia value
    int sepiaRed, sepiaGreen, sepiaBlue;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // using sepia formula to calculate the new sepia values
            sepiaRed = round((float) (image[i][j].rgbtRed * 0.393) +
                             ((float) image[i][j].rgbtGreen * 0.769) +
                             ((float) image[i][j].rgbtBlue * 0.189));
            sepiaGreen = round((float) (image[i][j].rgbtRed * 0.349) +
                               ((float) image[i][j].rgbtGreen * 0.686) +
                               ((float) image[i][j].rgbtBlue * 0.168));
            sepiaBlue = round((float) (image[i][j].rgbtRed * 0.272) +
                              ((float) image[i][j].rgbtGreen * 0.534) +
                              ((float) image[i][j].rgbtBlue * 0.131));

            // if the sepia value exceeds the maximum value then thresholding it to the maximum
            // value i.e 255
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }
            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }
            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }

            // assigning the sepia values to the original r, g, b values
            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // creating a temporary r, g, b integers to store the values
    int temporaryRed, temporaryGreen, temporaryBlue;
    int n = width - 1;

    // iterating through all the rows
    for (int i = 0; i < height; i++)
    {
        // only iterating till the half of the column because the other half will be automatically
        // be swapped
        for (int j = 0; j < width / 2; j++)
        {
            // assigning the initial pixels r, g, b values to temporary
            temporaryRed = image[i][j].rgbtRed;
            temporaryGreen = image[i][j].rgbtGreen;
            temporaryBlue = image[i][j].rgbtBlue;

            // assigning the corresponding mirror pixel locations r, g, b values to the initial
            // pixel
            image[i][j].rgbtRed = image[i][n - j].rgbtRed;
            image[i][j].rgbtGreen = image[i][n - j].rgbtGreen;
            image[i][j].rgbtBlue = image[i][n - j].rgbtBlue;

            // assigning the initial pixels r, g, b values to the corresponding mirror location
            // pixel
            image[i][n - j].rgbtRed = temporaryRed;
            image[i][n - j].rgbtGreen = temporaryGreen;
            image[i][n - j].rgbtBlue = temporaryBlue;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // copying the image and storing it in originalImage which will later be used to take average
    RGBTRIPLE originalImage[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            originalImage[i][j].rgbtRed = image[i][j].rgbtRed;
            originalImage[i][j].rgbtGreen = image[i][j].rgbtGreen;
            originalImage[i][j].rgbtBlue = image[i][j].rgbtBlue;
        }
    }

    // declaring integers to store the sum and average of the pixels boxs r, g, b values
    int averageRed, averageGreen, averageBlue;
    int sumRed, sumGreen, sumBlue;

    // n to count the number of pixels in the box
    int n;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // initializing n to 9 and sum r, g, b values to 0 before every blurring operation
            n = 9;
            sumRed = 0;
            sumGreen = 0;
            sumBlue = 0;

            // loop to check the box of the corresponding pixel
            for (int k = i - 1; k <= i + 1; k++)
            {
                for (int l = j - 1; l <= j + 1; l++)
                {
                    // handling for the edge cases
                    if (k < 0 || l < 0 || k >= height || l >= width)
                    {
                        n--;
                        continue;
                    }
                    else
                    {
                        // sum of r, g, b values of the box around the pixel
                        sumRed += originalImage[k][l].rgbtRed;
                        sumGreen += originalImage[k][l].rgbtGreen;
                        sumBlue += originalImage[k][l].rgbtBlue;
                    }
                }
            }

            // average of the r, g, b values of the box
            averageRed = round((float) sumRed / n);
            averageGreen = round((float) sumGreen / n);
            averageBlue = round((float) sumBlue / n);

            // setting the average value to the images r, g, b value
            image[i][j].rgbtRed = averageRed;
            image[i][j].rgbtGreen = averageGreen;
            image[i][j].rgbtBlue = averageBlue;
        }
    }
    return;
}
