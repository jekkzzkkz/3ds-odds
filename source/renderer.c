#include <citro3d.h>
#include <3ds.h>

void renderer_init(void)
{
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
}

void renderer_exit(void)
{
    C3D_Fini();
}
