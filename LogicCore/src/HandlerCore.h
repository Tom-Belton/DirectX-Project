#pragma once

#include <vector>

// Gives the functions for the cache handling
// Not the cache list still needs to be created
class HandlerCore
{
protected:
	

	template<typename T1>
	void AddToHandlerList(std::vector<T1*>& list, T1* toAdd)
	{
		// A code of 0 or greater already exist so ignore
		if (toAdd->Code > -1) { return; }

		// Gets a code (initialy size of the list)
		int code = list.size();
		// Checks if there is a free code to use
		if (m_UnusedCodes.size() > 0)
		{
			// O(1)
			code = m_UnusedCodes[m_UnusedCodes.size() - 1];
			m_UnusedCodes.pop_back();
		}
		// Adds to the list
		toAdd->Code = code;
		list.push_back(toAdd);

		
	}
	template<typename T1>
	void RemoveFromHandlerList(std::vector<T1*>& list, T1* toRemove)
	{
		// O(n)
		for (int i = 0; i < list.size(); i++)
		{
			if (list[i]->Code != toRemove->Code) { continue; }
			m_UnusedCodes.push_back(toRemove->Code);

			// adds the last cache value to the point
			list[i] = list.back();
			// Deletes the back point for a removal of O(1)
			list.pop_back();

			toRemove->Code = -1;

			return;

		}
	}

private:
	std::vector<int> m_UnusedCodes = {};
};