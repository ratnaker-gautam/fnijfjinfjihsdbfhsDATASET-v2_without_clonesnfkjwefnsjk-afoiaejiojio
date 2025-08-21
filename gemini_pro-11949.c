//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Simple 2D vector
typedef struct vec2 {
    float x, y;
} vec2;

// Vector addition
vec2 vec2_add(vec2 a, vec2 b) {
    return (vec2){a.x + b.x, a.y + b.y};
}

// Vector subtraction
vec2 vec2_sub(vec2 a, vec2 b) {
    return (vec2){a.x - b.x, a.y - b.y};
}

// Vector dot product
float vec2_dot(vec2 a, vec2 b) {
    return a.x * b.x + a.y * b.y;
}

// Vector cross product
float vec2_cross(vec2 a, vec2 b) {
    return a.x * b.y - a.y * b.x;
}

// Vector length
float vec2_len(vec2 v) {
    return sqrtf(vec2_dot(v, v));
}

// Vector normalization
vec2 vec2_norm(vec2 v) {
    float len = vec2_len(v);
    return (vec2){v.x / len, v.y / len};
}

// Line segment
typedef struct line_segment {
    vec2 a, b;
} line_segment;

// Check if a point is on a line segment
int point_on_segment(vec2 p, line_segment s) {
    vec2 v = vec2_sub(s.b, s.a);
    vec2 w = vec2_sub(p, s.a);
    return (vec2_dot(v, w) >= 0) && (vec2_dot(v, vec2_sub(w, v)) <= 0);
}

// Check if two line segments intersect
int line_segments_intersect(line_segment s1, line_segment s2) {
    float d1 = vec2_cross(vec2_sub(s1.b, s1.a), vec2_sub(s2.a, s1.a));
    float d2 = vec2_cross(vec2_sub(s1.b, s1.a), vec2_sub(s2.b, s1.a));
    float d3 = vec2_cross(vec2_sub(s2.b, s2.a), vec2_sub(s1.a, s2.a));
    float d4 = vec2_cross(vec2_sub(s2.b, s2.a), vec2_sub(s1.b, s2.a));
    
    return (d1 * d2 < 0) && (d3 * d4 < 0);
}

// Intersection point of two line segments
vec2 line_segments_intersection(line_segment s1, line_segment s2) {
    if (!line_segments_intersect(s1, s2)) {
        return (vec2){NAN, NAN};
    }
    
    float d1 = vec2_cross(vec2_sub(s1.b, s1.a), vec2_sub(s2.a, s1.a));
    float d2 = vec2_cross(vec2_sub(s1.b, s1.a), vec2_sub(s2.b, s1.a));
    float t = d1 / (d1 - d2);
    
    return vec2_add(s1.a, vec2_sub(s1.b, s1.a));
}

int main() {
    // Define two line segments
    line_segment s1 = {{0, 0}, {1, 1}};
    line_segment s2 = {{0, 1}, {1, 0}};
    
    // Check if the line segments intersect
    int intersect = line_segments_intersect(s1, s2);
    
    if (intersect) {
        // Find the intersection point
        vec2 intersection = line_segments_intersection(s1, s2);
        
        // Print the intersection point
        printf("Intersection point: (%f, %f)\n", intersection.x, intersection.y);
    } else {
        // Print that the line segments do not intersect
        printf("Line segments do not intersect.\n");
    }
    
    return 0;
}