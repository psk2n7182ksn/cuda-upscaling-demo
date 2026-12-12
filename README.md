# Upscaling images
This small project reads all images from a directory, and upscales the images by a factor 2, and writes them out to a different directory.
To do the upscaling, it uses the NPPI function `nppiResizeSqrPixel_8u_C1R`, see [here](https://docs.nvidia.com/cuda/npp/image_geometry_transforms.html#group__image__resize_1image_resize) for documentation.

The program was made to work with one specific dataset only.
Therefore it can only read greyscale images in the `.tiff` format, and writes out in the `.jpg` format.

## Data
Data comes from the USC Viterbi School of Engineering's SIPI Image Database, located [here](https://sipi.usc.edu/database/database.php).
Specifically, the textures and sequences sets are included in this project.
To 

## How to run
First you have to unpack the data by running the `unpack.sh` script in the `data` directory.
Next, run the `build.sh` script.
Finally, you can run the program as `run.sh`, which will write the output to `runlog.txt`.

The executable file is `bin/upscaling.exe`.
To run the program, you can pass command line arguments `-in`, and `-out` to point to the input and output directories.
Since reading in the `.tiff` produces a lot of "Unknown tag..." warnings, you might want to add `2> /dev/null` to the command
line to hide these warnings.

## Struggles
During development of this small project, I ran into the following issues:
- Most image databases contain colour images, while the helper functionality provided in the course lab can only work with greyscale images.
- The input images in `.tiff` format cannot be viewed in the online lab environement
- Passing around variables of type `ImageNPP_8u_C1` in the code is difficult, because its implementatino lacks a copy or move constructor.
- A lot of time was spent on figuring out how to transform data from the type that is read in to a type that the NPPI library can use.
- To do upscaling on a colour image, you need to use different data types in the NPPI library.

