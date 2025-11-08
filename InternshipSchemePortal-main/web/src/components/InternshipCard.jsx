import React from "react";
import { FiBriefcase, FiMapPin, FiClock, FiTrendingUp } from "react-icons/fi";

const InternshipCard = ({ internship, isSelected, onSelect }) => {
  const { title, company, logo, location, duration, match } = internship;

  return (
    <div
      className={`glass-card p-6 cursor-pointer transition-all duration-300 ${
        isSelected
          ? "border-neon-blue/80 scale-105"
          : "hover:border-neon-blue/50"
      }`}
      onClick={onSelect}
    >
      <div className="flex items-start justify-between">
        <div className="flex items-center space-x-4">
          <img
            src={logo}
            alt={`${company} logo`}
            className="w-12 h-12 rounded-lg bg-white p-1"
          />
          <div>
            <h3 className="font-bold text-lg text-white">{title}</h3>
            <p className="text-gray-300">{company}</p>
          </div>
        </div>
        <div className="flex flex-col items-end">
          <div className="relative">
            <div className="w-16 h-16">
              <svg className="w-full h-full" viewBox="0 0 36 36">
                <path
                  className="text-dark-600"
                  d="M18 2.0845
                    a 15.9155 15.9155 0 0 1 0 31.831
                    a 15.9155 15.9155 0 0 1 0 -31.831"
                  fill="none"
                  stroke="currentColor"
                  strokeWidth="3"
                />
                <path
                  className="text-neon-green"
                  strokeDasharray={`${match}, 100`}
                  d="M18 2.0845
                    a 15.9155 15.9155 0 0 1 0 31.831
                    a 15.9155 15.9155 0 0 1 0 -31.831"
                  fill="none"
                  stroke="currentColor"
                  strokeWidth="3"
                  strokeLinecap="round"
                />
              </svg>
              <div className="absolute inset-0 flex items-center justify-center">
                <span className="text-lg font-bold text-neon-green">
                  {match}%
                </span>
              </div>
            </div>
          </div>
          <p className="text-xs text-gray-400 mt-1">Match</p>
        </div>
      </div>

      <div className="mt-4 pt-4 border-t border-dark-600/50 flex items-center justify-between text-sm text-gray-400">
        <div className="flex items-center space-x-2">
          <FiMapPin />
          <span>{location}</span>
        </div>
        <div className="flex items-center space-x-2">
          <FiClock />
          <span>{duration}</span>
        </div>
      </div>
    </div>
  );
};

export default InternshipCard;
