#include <glib.h>
#include <math.h>
#include <string.h>

#include "converter.h"

/* Compile the production converter implementation into this standalone test. */
#include "converter.c"

static void
test_angle_conversion(void)
{
	g_assert_cmpfloat_with_epsilon(deg2rad(180.0f), (float)G_PI, 0.00001);
	g_assert_cmpfloat_with_epsilon(rad2deg(deg2rad(-73.25f)), -73.25f, 0.00001);
}

static void
test_web_mercator_round_trip(void)
{
	float latitude = deg2rad(47.6205f);
	float longitude = deg2rad(-122.3493f);
	int x = lon2pixel(8.0f, longitude);
	int y = lat2pixel(8.0f, latitude);

	g_assert_cmpfloat_with_epsilon(pixel2lon(8.0f, x), longitude, 0.0001);
	g_assert_cmpfloat_with_epsilon(pixel2lat(8.0f, y), latitude, 0.0001);
}

static void
test_distance_and_bearing(void)
{
	float one_degree_east = deg2rad(1.0f);
	float distance = get_distance(0.0, 0.0, 0.0, one_degree_east);
	float bearing = get_bearing(0.0, 0.0, 0.0, one_degree_east);

	g_assert_cmpfloat_with_epsilon(distance, 111.195, 0.01);
	g_assert_cmpfloat_with_epsilon(bearing, (float)(G_PI / 2.0), 0.0001);
	g_assert_cmpfloat_with_epsilon(
		get_bearing(0.0, 0.0, deg2rad(1.0f), 0.0),
		0.0f,
		0.0001);
}

static void
test_coordinate_formatting(void)
{
	char *latitude_seconds;
	char *longitude_seconds;

	g_assert_cmpstr(latdeg2latmin(37.7749f), ==, "37°46.494' N");
	g_assert_cmpstr(latdeg2latmin(-0.5f), ==, "0°30.000' S");
	g_assert_cmpstr(londeg2lonmin(-122.4194f), ==, "122°25.164' W");
	g_assert_cmpstr(londeg2lonmin(0.5f), ==, "0°30.000' E");

	latitude_seconds = latdeg2latsec(37.7749f);
	g_assert_true(g_str_has_prefix(latitude_seconds, "37°46'29.63"));
	g_assert_true(g_str_has_suffix(latitude_seconds, " N"));
	g_assert_nonnull(strchr(latitude_seconds, 34));

	longitude_seconds = londeg2lonsec(-122.4194f);
	g_assert_true(g_str_has_prefix(longitude_seconds, "122°25'9.85"));
	g_assert_true(g_str_has_suffix(longitude_seconds, " W"));
	g_assert_nonnull(strchr(longitude_seconds, 34));
}

int
main(int argc, char **argv)
{
	g_test_init(&argc, &argv, NULL);
	g_test_add_func("/converter/angles", test_angle_conversion);
	g_test_add_func("/converter/web-mercator-round-trip", test_web_mercator_round_trip);
	g_test_add_func("/converter/distance-and-bearing", test_distance_and_bearing);
	g_test_add_func("/converter/coordinate-formatting", test_coordinate_formatting);
	return g_test_run();
}
