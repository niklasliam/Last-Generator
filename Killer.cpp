#include "Killer.h"
#include <map>
#include <queue>


/// <summary>
/// The BFS that will make the Killer know the fastest route to the player, by calculating the shortest path
/// to the desired position. The BFS algorithm goes through every possible move step by step and then in the end,
/// returns the most efficient one.
/// </summary>
CKiller::Node CKiller::HuntPlayer(const std::vector<std::vector<char>>& a_cRoom,
	int32_t a_iRoomX,
	int32_t a_iRoomY,
	int32_t a_iPlayerX,
	int32_t a_iPlayerY,
	const CStructLibrary& a_structs,
	const CStructLibrary::Killer& a_killer)
{
	//The queue for the BFS, saves positions that need to be checked 
	std::queue<Node> q;
	//Saves for every position where the killer came from to track the path later on
	std::map<std::pair<int32_t, int32_t>, std::pair<int32_t, int32_t>> parent;

	//The starting node, the current killer position
	Node start = { a_killer.m_iKillerPosX, a_killer.m_iKillerPosY };
	//The target node, the player that should be reached
	Node target = { a_iPlayerX, a_iPlayerY };

	//Start the BFS algorithm at the current killer position 
	q.push(start);
	//The parent node to register that it wont go further back
	parent[{start.x, start.y}] = { M_I_VALUE_NEGATIVE_ONE, M_I_VALUE_NEGATIVE_ONE };

	//The moving directions
	int32_t dx[M_I_VALUE_FOUR] = { M_I_VALUE_ONE, M_I_VALUE_NEGATIVE_ONE, M_I_VALUE_ZERO, M_I_VALUE_ZERO };
	int32_t dy[M_I_VALUE_FOUR] = { M_I_VALUE_ZERO, M_I_VALUE_ZERO, M_I_VALUE_ONE, M_I_VALUE_NEGATIVE_ONE };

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
			while (parent[{step.x, step.y}] != std::pair<int32_t, int32_t>{start.x, start.y})
			{
				//Get the patent nodes of the current position
				auto p = parent[{step.x, step.y}];
				step = { p.first, p.second };
			}
			//Step is the next position for the killer
			return step;
		}

		//Check all neighbours
		for (int32_t i = M_I_VALUE_ZERO; i < M_I_VALUE_FOUR; i++)
		{
			int32_t nx = current.x + dx[i];
			int32_t ny = current.y + dy[i];

			//Check if neighbour is inside of valid room
			if (nx >= M_I_VALUE_ZERO && nx < a_iRoomX && ny >= M_I_VALUE_ZERO && ny < a_iRoomY)
			{
				//Symbol for neigbour spot
				m_cTile = a_cRoom[ny][nx];
				//Only enter valid spaces (empty, player, or palette)
				if (m_cTile == M_C_EMPT_CMD || m_cTile == M_C_PLR_CMD || m_cTile == M_C_PLTT_CMD)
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
