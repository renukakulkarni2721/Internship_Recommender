import React from "react";
import {
  FiSliders,
  FiMapPin,
  FiBriefcase,
  FiDollarSign,
  FiCode,
  FiX,
} from "react-icons/fi";

const FilterSection = ({ title, children }) => (
  <div className="py-6 border-b border-dark-600/50">
    <h3 className="text-sm font-semibold text-gray-400 uppercase tracking-wider mb-4 px-6">
      {title}
    </h3>
    <div className="px-6 space-y-3">{children}</div>
  </div>
);

const FilterSidebar = () => {
  return (
    <aside className="w-80 bg-dark-800/50 border-r border-dark-600/50 flex-shrink-0 flex flex-col">
      <div className="h-20 flex items-center px-6 border-b border-dark-600/50">
        <h2 className="text-xl font-bold gradient-text">Filter & Refine</h2>
      </div>

      <div className="flex-1 overflow-y-auto">
        <FilterSection title="Role Type">
          {[
            "Software Engineer",
            "Product Manager",
            "Designer",
            "Data Scientist",
          ].map((type) => (
            <label
              key={type}
              className="flex items-center space-x-3 cursor-pointer"
            >
              <input
                type="checkbox"
                className="form-checkbox bg-dark-700 border-dark-500 text-neon-blue focus:ring-neon-blue/30"
              />
              <span className="text-gray-300">{type}</span>
            </label>
          ))}
        </FilterSection>

        <FilterSection title="Location">
          {["Remote", "New York, NY", "San Francisco, CA", "Austin, TX"].map(
            (loc) => (
              <label
                key={loc}
                className="flex items-center space-x-3 cursor-pointer"
              >
                <input
                  type="checkbox"
                  className="form-checkbox bg-dark-700 border-dark-500 text-neon-blue focus:ring-neon-blue/30"
                />
                <span className="text-gray-300">{loc}</span>
              </label>
            )
          )}
        </FilterSection>

        <FilterSection title="Skills">
          <div className="flex flex-wrap gap-2">
            {["React", "Python", "Go", "AWS", "Figma", "TypeScript"].map(
              (skill) => (
                <span
                  key={skill}
                  className="skill-tag cursor-pointer hover:bg-neon-purple/30"
                >
                  {skill}
                </span>
              )
            )}
          </div>
        </FilterSection>

        <FilterSection title="Stipend Range">
          <input
            type="range"
            min="0"
            max="10000"
            defaultValue="4000"
            className="w-full"
          />
          <div className="flex justify-between text-xs text-gray-400">
            <span>$0</span>
            <span>$10k+</span>
          </div>
        </FilterSection>
      </div>

      <div className="p-6 border-t border-dark-600/50">
        <button className="w-full neon-button">Apply Filters</button>
      </div>
    </aside>
  );
};

export default FilterSidebar;
