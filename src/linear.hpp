#pragma once

#include <iostream>

namespace linear
{
    struct vec4
    {
        float x,y,z,w;
    };

    struct vec3
    {
        float x,y,z;

        vec3(float xx, float yy, float zz)
        {
            x = xx;
            y = yy;
            z = zz;
        }
    };

    struct vec2
    {
        float x,y;

        vec2(float xx, float yy)
        {
            x = xx;
            y = yy;
        }
    };

    struct mat4
    {
        linear::vec4 c[4] = {};
    };

    inline linear::mat4 identity()
    {
        linear::mat4 r;

        r.c[0].x = 1.0f;
        r.c[1].y = 1.0f;
        r.c[2].z = 1.0f;
        r.c[3].w = 1.0f;

        return r;
    };

    inline linear::mat4 MatMultiply(const linear::mat4& a, const linear::mat4& b)
    {
        linear::mat4 r;

        // First row
        r.c[0].x = (a.c[0].x * b.c[0].x) + (a.c[1].x * b.c[0].y) + (a.c[2].x * b.c[0].z) + (a.c[3].x * b.c[0].w);
        r.c[1].x = (a.c[0].x * b.c[1].x) + (a.c[1].x * b.c[1].y) + (a.c[2].x * b.c[1].z) + (a.c[3].x * b.c[1].w);
        r.c[2].x = (a.c[0].x * b.c[2].x) + (a.c[1].x * b.c[2].y) + (a.c[2].x * b.c[2].z) + (a.c[3].x * b.c[2].w);
        r.c[3].x = (a.c[0].x * b.c[3].x) + (a.c[1].x * b.c[3].y) + (a.c[2].x * b.c[3].z) + (a.c[3].x * b.c[3].w);

        // Second row
        r.c[0].y = (a.c[0].y * b.c[0].x) + (a.c[1].y * b.c[0].y) + (a.c[2].y * b.c[0].z) + (a.c[3].y * b.c[0].w);
        r.c[1].y = (a.c[0].y * b.c[1].x) + (a.c[1].y * b.c[1].y) + (a.c[2].y * b.c[1].z) + (a.c[3].y * b.c[1].w);
        r.c[2].y = (a.c[0].y * b.c[2].x) + (a.c[1].y * b.c[2].y) + (a.c[2].y * b.c[2].z) + (a.c[3].y * b.c[2].w);
        r.c[3].y = (a.c[0].y * b.c[3].x) + (a.c[1].y * b.c[3].y) + (a.c[2].y * b.c[3].z) + (a.c[3].y * b.c[3].w);

        // Third row
        r.c[0].z = (a.c[0].z * b.c[0].x) + (a.c[1].z * b.c[0].y) + (a.c[2].z * b.c[0].z) + (a.c[3].z * b.c[0].w);
        r.c[1].z = (a.c[0].z * b.c[1].x) + (a.c[1].z * b.c[1].y) + (a.c[2].z * b.c[1].z) + (a.c[3].z * b.c[1].w);
        r.c[2].z = (a.c[0].z * b.c[2].x) + (a.c[1].z * b.c[2].y) + (a.c[2].z * b.c[2].z) + (a.c[3].z * b.c[2].w);
        r.c[3].z = (a.c[0].z * b.c[3].x) + (a.c[1].z * b.c[3].y) + (a.c[2].z * b.c[3].z) + (a.c[3].z * b.c[3].w);

        // Fourth row
        r.c[0].w = (a.c[0].w * b.c[0].x) + (a.c[1].w * b.c[0].y) + (a.c[2].w * b.c[0].z) + (a.c[3].w * b.c[0].w);
        r.c[1].w = (a.c[0].w * b.c[1].x) + (a.c[1].w * b.c[1].y) + (a.c[2].w * b.c[1].z) + (a.c[3].w * b.c[1].w);
        r.c[2].w = (a.c[0].w * b.c[2].x) + (a.c[1].w * b.c[2].y) + (a.c[2].w * b.c[2].z) + (a.c[3].w * b.c[2].w);
        r.c[3].w = (a.c[0].w * b.c[3].x) + (a.c[1].w * b.c[3].y) + (a.c[2].w * b.c[3].z) + (a.c[3].w * b.c[3].w);

        return r;
    }

    inline void translate(linear::mat4& m, const linear::vec3 pos)
    {
        linear::mat4 t = linear::identity();

        t.c[3].x = pos.x;
        t.c[3].y = pos.y;
        t.c[3].z = pos.z;

        m = linear::MatMultiply(t, m);
    }

    inline void scale(linear::mat4& m, const linear::vec3 scale)
    {
        linear::mat4 s = linear::identity();

        s.c[0].x = scale.x;
        s.c[1].y = scale.y;
        s.c[2].z = scale.z;

        m = linear::MatMultiply(s, m);
    }

    inline void ortho(linear::mat4& m, float l, float r, float t, float b, float n, float f)
    {
        linear::mat4 o = linear::identity();

        // Maps a specific vertex from [l,r], [b,t], [n,f] into OpenGL clip space [-1,1]
        o.c[0].x = 2 / (r - l);
        o.c[1].y = 2 / (t - b);
        o.c[2].z = -2 / (f - n); // Negative scaling because OpenGL looks down the -z axis
        o.c[3].x = (-l - r) / (r - l);
        o.c[3].y = (-t - b) / (t - b);
        o.c[3].z = (-f - n) / (f - n);

        m = o;
    }

    inline void print_mat4(const linear::mat4& m)
    {
        for(int i = 0; i < 4; i++)
        {
            const linear::vec4 *col = &m.c[i];

            std::cout << "PRINTING COLUMN #" << i << " " << col->x << "," << col->y << "," << col->z << "," << col->w << "\n";
        }
    }
}
