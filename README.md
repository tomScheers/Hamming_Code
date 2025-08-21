# Hamming Code
A hamming code is a method of error-correcting data.
In short, you have 11 message bits, and 5 parity bits. To these bits you perform a set of operations which allows you to conclude whether or not an error has occured.
In this case if the bits are still completely error-free, it'll simply do nothing. However, if exactly one error has occured it's able to detect this and flip that singular bit to it's oppropriate value. It is also able to detect whether two or more errors have occured, unfortunately however it's unable to correct those errors.

## Running the program
To run my program you simply compile it using the ```make``` command, after that you can just execute the executable ```bin/hamming_code``` and it runs a small demo.

## Additional links
If you want an indepth explanation of how hamming codes work you can watch a video on youtube [here](https://www.youtube.com/watch?v=X8jsijhllIA).
