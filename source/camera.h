#ifndef CAMERA_H
#define CAMERA_H

#include <3ds.h>
#include <citro3d.h>

void camera_init(void);
C3D_Mtx* camera_get_projection(void);

#endif
