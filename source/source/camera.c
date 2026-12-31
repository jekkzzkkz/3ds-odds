#include "camera.h"

static C3D_Mtx projection;

void camera_init(void)
{
    Mtx_Persp(
        &projection,
        C3D_AngleFromDegrees(60.0f),
        400.0f / 240.0f,
        0.1f,
        100.0f,
        false
    );
}

C3D_Mtx* camera_get_projection(void)
{
    return &projection;
}
