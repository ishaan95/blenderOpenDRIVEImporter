#include "Lane.h"
#include "LaneSection.h"
#include "Math.hpp"
#include "Mesh.h"
#include "OpenDriveMap.h"
#include "Road.h"

#include <fstream>
#include <iostream>
#include <stdio.h>
#include <vector>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        printf("ERROR: too few arguments\n");
        return -1;
    }
    odr::OpenDriveMap odr_map(argv[1]);
    const double eps = 0.1;

    std::vector<odr::Vec3D> lane_pts;
    std::vector<odr::Vec3D> roadmark_pts;

    for (odr::Road road : odr_map.get_roads())
    {
        printf("road: %s, length: %.2f\n", road.id.c_str(), road.length);
        for (odr::LaneSection lanesection : road.get_lanesections())
        {
            const double s_start = lanesection.s0;
            const double s_end = road.get_lanesection_end(lanesection);

            for (odr::Lane lane : lanesection.get_lanes())
            {
                auto lane_mesh = road.get_lane_mesh(lane, eps);
                lane_pts.insert(lane_pts.end(), lane_mesh.vertices.begin(), lane_mesh.vertices.end());

                auto roadmarks = lane.get_roadmarks(s_start, s_end);
                for (const auto& roadmark : roadmarks)
                {
                    auto roadmark_mesh = road.get_roadmark_mesh(lane, roadmark, eps);
                    roadmark_pts.insert(roadmark_pts.end(), roadmark_mesh.vertices.begin(), roadmark_mesh.vertices.end());
                }
            }
        }
    }

    // Fix printf format to match size_type
    printf("Finished, got %llu lane points, %llu roadmark points\n",
           static_cast<unsigned long long>(lane_pts.size()),
           static_cast<unsigned long long>(roadmark_pts.size()));

    odr::RoadNetworkMesh road_network_mesh = odr_map.get_road_network_mesh(eps);

    // Use public member variables instead of get_*_mesh() methods
    std::ofstream lanes_file("../output/lanes.obj");
    lanes_file << road_network_mesh.lanes_mesh.get_obj() << std::endl;
    lanes_file.close();
    std::cout << "Saved lanes.obj successfully." << std::endl;

    std::ofstream objects_file("../output/objects.obj");
    objects_file << road_network_mesh.road_objects_mesh.get_obj() << std::endl;
    objects_file.close();
    std::cout << "Saved objects.obj successfully." << std::endl;

    std::ofstream roadmarkings_file("../output/roadmarkings.obj");
    roadmarkings_file << road_network_mesh.roadmarks_mesh.get_obj() << std::endl;
    roadmarkings_file.close();
    std::cout << "Saved roadmarkings.obj successfully." << std::endl;

    return 0;
}
