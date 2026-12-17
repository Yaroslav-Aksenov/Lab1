namespace Emergency;

public static class Search
{
    // Перегрузка 1: поиск по названию
    public static Infrastructure? Find(List<Infrastructure> items, string name)
    {
        foreach (var item in items)
        {
            if (item.Title == name)
            {
                return item;
            }
        }
        return null;
    }

    // Перегрузка 2: поиск по инвентарному номеру
    public static Infrastructure? Find(List<Infrastructure> items, int inventoryNumber)
    {
        foreach (var item in items)
        {
            if (item.InventoryNumber == inventoryNumber)
            {
                return item;
            }
        }
        return null;
    }
}