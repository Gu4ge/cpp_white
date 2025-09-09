#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

class Date
{
public:
    Date(int year, int month, int day)
    {
        if (month > 12 || month < 1)
        {
            throw invalid_argument("Month value is invalid: " + to_string(month));
        }
        else if (day > 31 || day < 1)
        {
            throw invalid_argument("Day value is invalid: " + to_string(day));
        }
        else
        {
            year_ = year;
            month_ = month;
            day_ = day;
        }
    }

    int GetYear() const { return year_; }
    int GetMonth() const { return month_; }
    int GetDay() const { return day_; }

private:
    int year_;
    int month_;
    int day_;
};

bool operator<(const Date &lhs, const Date &rhs)
{
    if (lhs.GetYear() != rhs.GetYear())
    {
        return lhs.GetYear() < rhs.GetYear();
    }
    if (lhs.GetMonth() != rhs.GetMonth())
    {
        return lhs.GetMonth() < rhs.GetMonth();
    }
    return lhs.GetDay() < rhs.GetDay();
}

ostream &operator<<(ostream &stream, const Date &date)
{
    stream << setw(4) << setfill('0') << date.GetYear() << "-" << setw(2) << setfill('0') << date.GetMonth() << "-" << setw(2) << setfill('0') << date.GetDay();
    return stream;
}

class Database
{
public:
    void AddEvent(const Date &date, const string &event)
    {
        events_[date].insert(event);
    }

    bool DeleteEvent(const Date &date, const string &event)
    {
        if (events_.count(date) && events_[date].count(event))
        {
            events_[date].erase(event);
            if (events_[date].empty())
            {
                events_.erase(date);
            }
            return true;
        }
        return false;
    }

    int DeleteDate(const Date &date)
    {
        if (events_.count(date))
        {
            int count = events_[date].size();
            events_.erase(date);
            return count;
        }
        return 0;
    }

    vector<string> Find(const Date &date) const
    {
        vector<string> result;
        if (events_.count(date))
        {
            result.assign(events_.at(date).begin(), events_.at(date).end());
        }
        return result;
    }

    void Print() const
    {
        for (const auto &[date, event_set] : events_)
        {
            for (const auto &event : event_set)
            {
                cout << date << " " << event << endl;
            }
        }
    }

private:
    map<Date, set<string>> events_;
};

Date ParseDate(const string &str)
{
    stringstream ss(str);
    int year, month, day;
    char dash1, dash2;

    if (ss >> year >> dash1 >> month >> dash2 >> day)
    {
        if (dash1 == '-' && dash2 == '-' && ss.eof())
        {
            return Date(year, month, day);
        }
    }
    throw invalid_argument("Wrong date format: " + str);
}

int main()
{
    Database db;

    string command;
    while (getline(cin, command))
    {
        if (command.empty())
            continue;

        stringstream ss(command);
        string operation;
        ss >> operation;

        try
        {
            if (operation == "Add")
            {
                string date_str, event;
                ss >> date_str >> event;
                Date date = ParseDate(date_str);
                db.AddEvent(date, event);
            }
            else if (operation == "Del")
            {
                string date_str;
                ss >> date_str;
                Date date = ParseDate(date_str);

                string event;
                if (ss >> event)
                {
                    if (db.DeleteEvent(date, event))
                    {
                        cout << "Deleted successfully" << endl;
                    }
                    else
                    {
                        cout << "Event not found" << endl;
                    }
                }
                else
                {
                    int count = db.DeleteDate(date);
                    cout << "Deleted " << count << " events" << endl;
                }
            }
            else if (operation == "Find")
            {
                string date_str;
                ss >> date_str;
                Date date = ParseDate(date_str);

                vector<string> events = db.Find(date);
                for (const auto &event : events)
                {
                    cout << event << endl;
                }
            }
            else if (operation == "Print")
            {
                db.Print();
            }
            else
            {
                cout << "Unknown command: " << operation << endl;
            }
        }
        catch (const exception &e)
        {
            cout << e.what() << endl;
        }
    }

    return 0;
}