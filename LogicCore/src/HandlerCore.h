#pragma once

#include <vector>

class HandlerCore
{
protected:
	

	template<typename T1>
	void AddToHandlerList(std::vector<T1*>& list, T1* toAdd)
	{
		if (toAdd->Code > -1) { return; }

		// Gets a code 
		int code = list.size();
		if (m_UnusedCodes.size() > 0)
		{
			// O(1)
			code = m_UnusedCodes[m_UnusedCodes.size() - 1];
			m_UnusedCodes.pop_back();
		}

		toAdd->Code = code;
		list.push_back(toAdd);

		
	}
	template<typename T1>
	void RemoveFromHandlerList(std::vector<T1*>& list, T1* toRemove)
	{
		// O(1)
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