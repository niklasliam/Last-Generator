#include "Killer.h"
#include <map>
#include <queue>


/// <summary>
/// The BFS that will make the Killer know the fastest route to the player, by calculating the shortest path
/// to the desired position. The BFS algorithm goes through every possible move step by step and then in the end,
/// returns the most efficient one.
/// I used this website https://www.geeksforgeeks.org/dsa/breadth-first-search-or-bfs-for-a-graph/ to understand the BFS
/// and got additional help from Perplexity AI to help me with this part of the code.
/// </summary>
CKiller::Node CKiller::HuntPlayer(const std::vector<std::vector<char>>& m_cRoom,
	int32_t m_iRoomX,
	int32_t m_iRoomY,
	int32_t m_iPlayerX,
	int32_t m_iPlayerY,
	const CStructLibrary& structs,
	const CStructLibrary::Killer& killer)
{
	//The queue for the BFS, saves positions that need to be checked 
	std::queue<Node> q;
	//Saves for every position where the killer came from to track the path later on
	std::map<std::pair<int, int>, std::pair<int, int>> parent;

	//The starting node, the current killer position
	Node start = { killer.m_iKillerPosX, killer.m_iKillerPosY };
	//The target node, the player that should be reached
	Node target = { m_iPlayerX, m_iPlayerY };

	//Start the BFS algorithm at the current killer position 
	q.push(start);
	//The parent node to register that it wont go further back
	parent[{start.x, start.y}] = { -1, -1 };

	//The moving directions
	int dx[4] = { 1, -1, 0, 0 };
	int dy[4] = { 0, 0, 1, -1 };

	//As long as there are positions in queue
	while (!q.empty())
	{
		//Get the next position from queue
		Node current = q.front();
		q.pop();

		//Check if the killer reached the player
		if (current.x == target.x && current.y == target.y)
		{
			//Go back step by step until starting node is reached, to get the first step towards plaer
			Node step = current;
			while (parent[{step.x, step.y}] != std::pair<int, int>{start.x, start.y})
			{
				//Get the patent nodes of the current position
				auto p = parent[{step.x, step.y}];
				step = { p.first, p.second };
			}
			//Step is the next position for the killer
			return step;
		}

		//Check all neighbours
		for (int i = 0; i < 4; i++)
		{
			int nx = current.x + dx[i];
			int ny = current.y + dy[i];

			//Check if neighbour is inside of valid room
			if (nx >= 0 && nx < m_iRoomX && ny >= 0 && ny < m_iRoomY)
			{
				//Symbol for neigbour spot
				char tile = m_cRoom[ny][nx];
				//Only enter valid spaces (empty or player)
				if (tile == ' ' || tile == 'P' || tile == 'T')
				{
					auto result = parent.find({ nx, ny });
					//Check if position was already visited
					if (result == parent.end())
					{
						//Save parent nodes for tracking of path 
						parent[{nx, ny}] = { current.x, current.y };
						//Put neighbour in queue for later examination
						q.push({ nx, ny });
					}
				}
			}
		}
	}
	//Killer stands still if no way was found
	return start;
}
