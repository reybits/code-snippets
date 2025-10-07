/**********************************************\
*
*  Determine if a polygon is convex or concave.
*  by Andrey A. Ugolnik
*  https://github.com/reybits
*
* Usage:
*     polygon::Vertex vers[] =
*     {
*         { 0.0f, 0.0f },
*         { 10.0f, 0.0f },
*         { 10.0f, 10.0f },
*         { 0.0f, 10.0f },
*     };
*
*     const Result convex = polygon::isConvex(vers, sizeof(vers) / sizeof(vers[0]));
*     if(convex == polygon::Result::WrongPolygon)
*     {
*         printf("Not a polygon\n");
*     }
*     else
*     {
*         printf("Polygon is %s\n", convex == polygon::Result::Convex
*             ? "convex"
*             : "concave");
*     }
*
*     return 0;
* }
*
\**********************************************/

namespace polygon
{
    struct Vertex
    {
        Vertex(float xx, float yy)
            : x(xx)
            , y(yy)
        {
        }

        float x, y;
    };

    enum class Result
    {
        WrongPolygon = 0,
        Convex,
        Concave
    };

    Result isConvex(const Vertex* p, unsigned count)
    {
        if (count < 3)
        {
            return Result::WrongPolygon;
        }

        unsigned flag = 0;
        for (unsigned i = 0; i < count; i++)
        {
            const unsigned j = (i + 1) % count;
            const unsigned k = (i + 2) % count;
            float z = (p[j].x - p[i].x) * (p[k].y - p[j].y);
            z -= (p[j].y - p[i].y) * (p[k].x - p[j].x);

            if (z < 0)
            {
                flag |= 1;
            }
            else if (z > 0)
            {
                flag |= 2;
            }

            if (flag == 3)
            {
                return Result::Concave;
            }
        }

        if (flag)
        {
            return Result::Convex;
        }

        return Result::WrongPolygon;
    }

} // namespace polygon
