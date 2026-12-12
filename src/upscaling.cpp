#include <iostream>
#include <fstream>
#include <filesystem>
#include <ImageIO.h>
#include <ImagesCPU.h>
#include <ImagesNPP.h>
// #include <npp.h>
// #include <nppi.h>
#include "FreeImage.h"

using namespace std;

// Upscale image by a factor of 2.0, using the NPPI function 'nppiResizeSqrPixel_8u_C1R'
void upscaleImage(const npp::ImageNPP_8u_C1 &oDeviceSrc, npp::ImageNPP_8u_C1 &oDeviceDst)
{
    // Set structs for input image: size, region of interest (ROI)
    NppiSize srcSize = {(int)oDeviceSrc.width(), (int)oDeviceSrc.height()};
    int srcPitch = oDeviceSrc.pitch();
    NppiRect srcROI = {0, 0, (int)oDeviceSrc.width(), (int)oDeviceSrc.height()};
    // srcROI.x = 0;
    // srcROI.y = 0;
    // srcROI.width = oDeviceSrc.width();
    // srcROI.height = oDeviceSrc.height();

    // Set interpolation constants
    int interpolationMode = NPPI_INTER_LANCZOS;
    double xFactor = 2.0;
    double yFactor = 2.0;
    double xShift = 0.0;
    double yShift = 0.0;

    // Initialize output image
    npp::ImageNPP_8u_C1 dstImage(oDeviceSrc.width() * xFactor, oDeviceSrc.height() * yFactor);
    
    // Set structs for output image: pitch, region of interest (ROI)
    int dstPitch = dstImage.pitch();
    NppiRect dstROI = {0, 0, (int)dstImage.width(), (int)dstImage.height()};
    // dstROI.x = 0;
    // dstROI.y = 0;
    // dstROI.width = dstImage.width();
    // dstROI.height = dstImage.height();

    // Execute scaling
    NppStatus status;
    status = nppiResizeSqrPixel_8u_C1R(oDeviceSrc.data(), srcSize, srcPitch, srcROI,
                                       dstImage.data(), dstPitch, dstROI,
                                       xFactor, yFactor, xShift, yShift, interpolationMode);
    if (status != NPP_SUCCESS)
    {
        cout << "Error while resizing file" << endl;
        exit(EXIT_FAILURE);
    }

    dstImage.swap(oDeviceDst);
}


// Read in file by name, apply upscaling, and write out upscaled image
void processFile(const string inFileName, const string outFileName)
{
    try
    {
        // Declare a host image object for an 8-bit greyscale image
        npp::ImageCPU_8u_C1 oHostSrc;
        
        // :oad greyscale image from disk
        npp::loadImage(inFileName, oHostSrc);

        // Declare a device image and copy construct from the host image,
        // i.e. upload host to device
        npp::ImageNPP_8u_C1 oDeviceSrc(oHostSrc);

        npp::ImageNPP_8u_C1 oDeviceDst;
        upscaleImage(oDeviceSrc, oDeviceDst);

        // Save image, directly from the device
        npp::saveImage(outFileName, oDeviceDst);

        // Free device memory
        nppiFree(oDeviceSrc.data());
        nppiFree(oDeviceDst.data());
    }
    catch (npp::Exception &rException)
    {
        std::cerr << "Program error! The following exception occurred: \n";
        std::cerr << rException << std::endl;
        std::cerr << "Aborting." << std::endl;

        exit(EXIT_FAILURE);
    }
}

// Process all regular files in directory 'inDirName', writing results to directory 'outDirName'
// Returns the number of processed files
uint processDirectory(const string inDirName, const string outDirName)
{
    namespace fs = std::filesystem;
    uint fileCount = 0;

    if (!fs::is_directory(inDirName))
    {
        cout << "Input directory " << inDirName << " does not exist" << endl;
        exit(EXIT_FAILURE);
    }
    if (!fs::is_directory(outDirName))
    {
        cout << "Output directory " << outDirName << " does not exist" << endl;
        exit(EXIT_FAILURE);
    }
    cout << "Processing directory: " << inDirName << ", writing output to: " << outDirName << endl;

    for (const auto &inFile : fs::directory_iterator(inDirName))
    {
        if (!inFile.is_regular_file())
            continue;
        fs::path outFile = outDirName / inFile.path().filename();
        outFile.replace_extension(".jpg");
        cout << "Processing file, in: " << inFile << ", out: " << outFile << endl;
        processFile(inFile.path(), outFile);
        fileCount++;
    }

    return fileCount;
}

// Parse command line arguments to find the 'in' and 'out' directories
std::pair<string, string> parseCmdArguments(int argc, char *argv[])
{
    // Set default input/output directories
    string inDirName = "data/input/";
    string outDirName = "data/output/";


    size_t iArg = 1; // first argument is executable name
    while (iArg < argc)
    {
        char *flag = argv[iArg];
        char *arg = argv[iArg + 1];
        if (strcmp(flag, "-in") == 0)
        {
            inDirName = string(argv[iArg + 1]);
            iArg += 2;
        }
        else if (strcmp(flag, "-out") == 0)
        {
            outDirName = argv[iArg + 1];
            iArg += 2;
        }   
        else
        {
            cout << "Unknown command line argument '" << flag << "'" << endl;
            iArg += 1;
        }
    }

    return {inDirName, outDirName};
}

int main(int argc, char *argv[])
{
    auto [inDirName, outDirName] = parseCmdArguments(argc, argv);

    uint fileCount = processDirectory(inDirName, outDirName);

    cout << "Finished. Processed " << fileCount << " files" << endl;

    return EXIT_SUCCESS;
}