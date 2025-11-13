#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char r, g, b;
} Pixel;

void apply_grayscale(Pixel *image, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        // Use simple average for grayscale
        unsigned char gray = (image[i].r + image[i].g + image[i].b) / 3;
        image[i].r = gray;
        image[i].g = gray;
        image[i].b = gray;
    }
}

void apply_invert(Pixel *image, int width, int height, int max_val) {
    for (int i = 0; i < width * height; i++) {
        image[i].r = max_val - image[i].r;
        image[i].g = max_val - image[i].g;
        image[i].b = max_val - image[i].b;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <filter> <input.ppm> <output.ppm>\n", argv[0]);
        fprintf(stderr, "Available filters: grayscale, invert\n");
        return 1;
    }

    char *filter_name = argv[1];
    char *input_filename = argv[2];
    char *output_filename = argv[3];

    FILE *fin = fopen(input_filename, "r");
    if (!fin) {
        perror("Error opening input file");
        return 1;
    }

    // --- Read PPM Header ---
    char magic[3];
    int width, height, max_val;
    if (fscanf(fin, "%2s %d %d %d", magic, &width, &height, &max_val) != 4 || strcmp(magic, "P3") != 0) {
        fprintf(stderr, "Error: Invalid or unsupported PPM format (only P3 ASCII is supported).\n");
        fclose(fin);
        return 1;
    }

    // --- Allocate Memory and Read Image Data ---
    Pixel *image = (Pixel *)malloc(width * height * sizeof(Pixel));
    if (!image) {
        fprintf(stderr, "Error: Unable to allocate memory for image.\n");
        fclose(fin);
        return 1;
    }

    for (int i = 0; i < width * height; i++) {
        if (fscanf(fin, "%hhu %hhu %hhu", &image[i].r, &image[i].g, &image[i].b) != 3) {
            fprintf(stderr, "Error reading pixel data.\n");
            free(image);
            fclose(fin);
            return 1;
        }
    }
    fclose(fin);

    // --- Apply the Filter ---
    if (strcmp(filter_name, "grayscale") == 0) {
        apply_grayscale(image, width, height);
    } else if (strcmp(filter_name, "invert") == 0) {
        apply_invert(image, width, height, max_val);
    } else {
        fprintf(stderr, "Error: Unknown filter '%s'.\n", filter_name);
        free(image);
        return 1;
    }

    // --- Write the New Image File ---
    FILE *fout = fopen(output_filename, "w");
    if (!fout) {
        perror("Error opening output file");
        free(image);
        return 1;
    }

    fprintf(fout, "P3\n%d %d\n%d\n", width, height, max_val);
    for (int i = 0; i < width * height; i++) {
        fprintf(fout, "%d %d %d\n", image[i].r, image[i].g, image[i].b);
    }
    fclose(fout);

    free(image);
    printf("Filter '%s' applied successfully to '%s' and saved as '%s'.\n", filter_name, input_filename, output_filename);

    return 0;
}