#include <stdio.h>
#include <stdlib.h>

#define SIZE 5000
#define STEPS 50

// This function draws a STRAIGHT line between two points.
// The "curve" in the image is an illusion made of many straight lines.
void draw_line(unsigned char img[SIZE][SIZE][3],
               int x0, int y0, int x1, int y1)
{
    int dx = abs(x1 - x0), dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;

    while (1)
    {
        if (x0 >= 0 && x0 < SIZE && y0 >= 0 && y0 < SIZE)
        {
            // Drawing Black lines
            img[y0][x0][0] = 0;
            img[y0][x0][1] = 0;
            img[y0][x0][2] = 0;
        }

        if (x0 == x1 && y0 == y1)
            break;
        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

int main()
{
    static unsigned char img[SIZE][SIZE][3];

    // 1. Fill background with White
    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++)
            img[y][x][0] = img[y][x][1] = img[y][x][2] = 255;

    int mid = SIZE / 2; // Center point (200)

    // 2. Draw the pattern
    // We loop from 0 to STEPS.
    // In every step, we draw 4 STRAIGHT lines, one for each quadrant.
    for (int i = 0; i <= STEPS; i++)
    {
        // 'dist' moves from the Center (0) outwards to the Edge (200)
        // 'inv_dist' moves from the Edge (200) inwards to the Center (0)
        int dist = i * mid / STEPS;
        int inv_dist = (STEPS - i) * mid / STEPS;

        // --- 1. Top Right Quadrant ---
        // Connect X-axis (moving right) to Y-axis (moving down)
        draw_line(img, mid + dist, mid, mid, mid - inv_dist);

        // --- 2. Top Left Quadrant ---
        // Connect X-axis (moving left) to Y-axis (moving down)
        draw_line(img, mid - dist, mid, mid, mid - inv_dist);

        // --- 3. Bottom Left Quadrant ---
        // Connect X-axis (moving left) to Y-axis (moving up)
        draw_line(img, mid - dist, mid, mid, mid + inv_dist);

        // --- 4. Bottom Right Quadrant ---
        // Connect X-axis (moving right) to Y-axis (moving up)
        draw_line(img, mid + dist, mid, mid, mid + inv_dist);
    }

    FILE *f = fopen("curve_pattern.ppm", "wb");
    fprintf(f, "P6\n%d %d\n255\n", SIZE, SIZE);
    fwrite(img, 1, SIZE * SIZE * 3, f);
    fclose(f);

    printf("Saved curve_pattern.ppm\n");
    return 0;
}