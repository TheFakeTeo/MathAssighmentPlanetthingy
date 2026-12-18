#include <raylib.h>
#include <raymath.h>
#include <rcamera.h>

struct Planet
{
	float radius;		// uniform scale
	float pivotSpeed;	// radians per second, rotation about z
	float orbitSpeed;	// radians per second, rotation about y
	float orbitOffset;	// distance from the sun along x
	Color color;
};

// Sun, Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus, Neptune
static const Planet planets[9] =
{
	{ 5.0f,  1.0f / 48.0f,  0.0f,          0.0f,  ORANGE },
	{ 0.5f,  1.0f / 117.0f, 1.0f / 0.5f,   10.0f, RED },
	{ 1.0f,  1.0f / 486.0f, 1.0f / 0.8f,   20.0f, YELLOW },
	{ 2.0f,  1.0f / 2.0f,   1.0f,          30.0f, GREEN },
	{ 1.5f,  1.0f / 2.2f,   1.0f / 2.0f,   40.0f, MAROON },
	{ 4.0f,  1.0f / 0.8f,   1.0f / 11.0f,  50.0f, BROWN },
	{ 3.0f,  1.0f,          1.0f / 29.0f,  60.0f, GOLD },
	{ 3.5f,  1.0f / 1.6f,   1.0f / 84.0f,  70.0f, PURPLE },
	{ 5.0f,  1.0f / 48.0f,  1.0f / 164.0f, 80.0f, BLUE }
};

int main()
{
	InitWindow(768, 768, "Solar System");

	Camera camera;
	camera.position = { 75.0f, 60.0f, 45.0f };
	camera.target = Vector3Zeros;
	camera.up = Vector3UnitY;
	camera.fovy = 90.0f;
	camera.projection = CAMERA_PERSPECTIVE;

	// One unit sphere (radius 1) shared by every planet; scale gives each its radius
	Mesh mesh = GenMeshSphere(1.0f, 32, 32);
	Material material = LoadMaterialDefault();

	while (!WindowShouldClose())
	{
		float time = GetTime();

		BeginDrawing();
		ClearBackground(WHITE);
		BeginMode3D(camera);

		for (int i = 0; i < 9; i++)
		{
			const Planet& p = planets[i];

			// Row-vector convention: transformations apply left to right.
			// 1. scale by radius, 2. pivot about z, 3. translate to orbit offset, 4. orbit about y.
			// All angles are in radians (no DEG2RAD).
			Matrix scale = MatrixScale(p.radius, p.radius, p.radius);
			Matrix pivot = MatrixRotateZ(p.pivotSpeed * time);
			Matrix translation = MatrixTranslate(p.orbitOffset, 0.0f, 0.0f);
			Matrix orbit = MatrixRotateY(p.orbitSpeed * time);
			Matrix world = scale * pivot * translation * orbit;

			material.maps[MATERIAL_MAP_DIFFUSE].color = p.color;
			DrawMesh(mesh, material, world);
		}

		EndMode3D();
		EndDrawing();
	}

	UnloadMesh(mesh);
	CloseWindow();
	return 0;
}