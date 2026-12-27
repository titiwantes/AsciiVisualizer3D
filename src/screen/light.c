#include <math.h>
#include "light.h"

static float dot(Point3D a, Point3D b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Light createLight(Point3D d, float intensity)
{
    float length = sqrtf(dot(d, d));

    if (length > 0)
        d = (Point3D){d.x / length, d.y / length, d.z / length};
    return (Light){d, intensity};
}

// Modèle de Phong : ambiante + diffuse + spéculaire
float computeLight(const Light *light, Point3D normal, Point3D view)
{
    float diffuse = dot(normal, light->direction);

    if (diffuse <= 0)
        return AMBIENT_LIGHT;

    Point3D reflected = {
        2 * diffuse * normal.x - light->direction.x,
        2 * diffuse * normal.y - light->direction.y,
        2 * diffuse * normal.z - light->direction.z,
    };
    float specular = powf(fmaxf(0, dot(view, reflected)), SPECULAR_EXPONENT);
    float direct = DIFFUSE_LIGHT * diffuse + SPECULAR_LIGHT * specular;

    return fminf(1, AMBIENT_LIGHT + light->intensity * direct);
}
