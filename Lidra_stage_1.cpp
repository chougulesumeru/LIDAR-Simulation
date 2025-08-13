// simulate a simplified ADAS lidar pipeline
// LIDAR simulation code:

#include <iostream>
#include <vector>
#include <random>

struct Point2D
{
    float x;
    float y;
};

class LidarSimulator
{
private:
    int numObstacles;
    int pointsPerObstacles;

    std::default_random_engine gen;
    std::normal_distribution<float> dist;

public:
    // using constructor

    LidarSimulator(int obstacles, int points)
        : numObstacles(obstacles),
          pointsPerObstacles(points),
          dist(0.0f, 0.5f)
    {
    }

    // generate simulated lidar points

    std::vector<Point2D> generationPoints()
    {
        std::vector<Point2D> pointCloud;

        for (int i = 0; i < numObstacles; ++i)
        {
            // spreading X direction
            float centerX = i * 0.3f;

            // spreading Y direction
            float centerY = (i % 2) * 2.0f;

            for (int j = 0; j < pointsPerObstacles; ++j)
            {
                Point2D p;

                p.x = centerX + dist(gen);
                p.y = centerY + dist(gen);
                pointCloud.push_back(p);
            }
        }

        return pointCloud;
    }

    void display_points(const std::vector<Point2D> &points)
    {
        std::cout << "generated Lidar points: \n";
        for (const auto &p : points)
        {
            std::cout << p.x << " " << p.y << "\n";
        }
    }
};

int main()
{
    int numObstacles, pointsPerObstacle;

    std::cout << "Enter the number of obstace:-";
    std::cin >> numObstacles;

    std::cout << "Enter points per obstacle:- ";
    std::cin >> pointsPerObstacle;

    // create simulation object
    LidarSimulator simulator(numObstacles, pointsPerObstacle);

    // generate and display data

    std::vector<Point2D> points = simulator.generationPoints();
    simulator.display_points(points);

    return 0;
}