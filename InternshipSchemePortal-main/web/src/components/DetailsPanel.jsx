import React from "react";
import {
  FiX,
  FiMapPin,
  FiClock,
  FiDollarSign,
  FiCheckCircle,
  FiExternalLink,
} from "react-icons/fi";

const DetailsPanel = ({ internship, onClose }) => {
  if (!internship) return null;

  const {
    title,
    company,
    logo,
    location,
    duration,
    stipend,
    skills,
    description,
    match,
  } = internship;

  return (
    <aside className="w-96 bg-dark-800/50 border-l border-dark-600/50 flex-shrink-0 flex flex-col transform transition-transform duration-300 ease-in-out">
      <div className="h-20 flex items-center justify-between px-6 border-b border-dark-600/50 flex-shrink-0">
        <div className="flex items-center space-x-4">
          <img
            src={logo}
            alt={`${company} logo`}
            className="w-10 h-10 rounded-lg bg-white p-1"
          />
          <div>
            <h2 className="font-bold text-lg text-white">{company}</h2>
            <p className="text-sm text-gray-400">Details</p>
          </div>
        </div>
        <button
          onClick={onClose}
          className="p-2 rounded-full hover:bg-dark-700"
        >
          <FiX size={20} />
        </button>
      </div>

      <div className="flex-1 p-6 overflow-y-auto">
        <h3 className="text-2xl font-bold text-white mb-2">{title}</h3>

        <div className="grid grid-cols-2 gap-4 text-sm text-gray-300 mb-6">
          <div className="flex items-center space-x-2">
            <FiMapPin className="text-neon-blue" />
            <span>{location}</span>
          </div>
          <div className="flex items-center space-x-2">
            <FiClock className="text-neon-blue" />
            <span>{duration}</span>
          </div>
          <div className="flex items-center space-x-2">
            <FiDollarSign className="text-neon-blue" />
            <span>{stipend}</span>
          </div>
          <div className="flex items-center space-x-2">
            <FiCheckCircle className="text-neon-green" />
            <span className="font-semibold text-neon-green">
              {match}% Match
            </span>
          </div>
        </div>

        <p className="text-gray-300 leading-relaxed mb-6">{description}</p>

        <div>
          <h4 className="font-semibold text-white mb-3">Required Skills</h4>
          <div className="flex flex-wrap gap-2">
            {skills.map((skill) => (
              <span key={skill} className="skill-tag">
                {skill}
              </span>
            ))}
          </div>
        </div>
      </div>

      <div className="p-6 border-t border-dark-600/50 flex-shrink-0">
        <button className="w-full neon-button group">
          <span className="flex items-center justify-center">
            Apply Now
            <FiExternalLink className="ml-2 transform transition-transform group-hover:translate-x-1" />
          </span>
        </button>
      </div>
    </aside>
  );
};

export default DetailsPanel;
