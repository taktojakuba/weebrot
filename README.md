# weebrot

Abstract wallpaper generator written in C++. Each run renders a new 1920×1080 image of the Mandelbrot set, zoomed to a random region.

![Example wallpaper](mandelbrot1.png)
![Example wallpaper](mandelbrot2.png)

## How it works

- Each run picks a random view. The center is between x = -1.4 and 0.2 and y = -1 and 1, and the width of the view is between 0.1 and 2.
- Each pixel is a complex number `c`. The program iterates `z = z² + c` starting from 0, up to 100 times.
- Points that stay bounded through all 100 steps are inside the set and get the background color. Points that escape are colored by their escape step, cycling through three colors.
- The image is saved as `output.png` using [stb_image_write.h](https://github.com/nothings/stb).

## Build and run

Download the header into the project folder, then compile and run:

```bash
curl -O https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h
make
./weebrot
```

## Usage

render to `output.png` in the current folder
```
weebrot
```

## Fun stats

- Each run is seeded from `std::random_device`, which allows up to 2^32 (about 4.3 billion) different images.
- Seeing every image at one per second would take about 136 years.
- Two runs match with a chance of about 1 in 4.3 billion.
- A single render can run up to about 207 million iterations (1920 × 1080 pixels at 100 steps each).
