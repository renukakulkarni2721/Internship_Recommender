import React, { useState } from "react";
import { useNavigate } from "react-router-dom";
import {
  FiUser,
  FiCode,
  FiTrendingUp,
  FiMapPin,
  FiCalendar,
  FiChevronsRight,
} from "react-icons/fi";

const steps = [
  {
    icon: <FiUser size={32} />,
    title: "Welcome, Future Intern!",
    description:
      "Let's find the perfect internship for you. Tell us a bit about yourself.",
    fields: [
      { name: "fullName", placeholder: "Full Name", type: "text" },
      { name: "university", placeholder: "University", type: "text" },
    ],
  },
  {
    icon: <FiCode size={32} />,
    title: "What are your skills?",
    description: "List the technologies and skills you're proficient in.",
    fields: [
      {
        name: "skills",
        placeholder: "e.g., React, Node.js, Python",
        type: "text",
      },
    ],
  },
  {
    icon: <FiTrendingUp size={32} />,
    title: "What are you looking for?",
    description: "Describe your ideal internship role or industry.",
    fields: [
      {
        name: "interests",
        placeholder: "e.g., Web Development, Data Science",
        type: "text",
      },
    ],
  },
  {
    icon: <FiMapPin size={32} />,
    title: "Preferences",
    description: "Any location or work-style preferences?",
    fields: [
      { name: "location", placeholder: "e.g., Remote, New York", type: "text" },
      {
        name: "workStyle",
        placeholder: "e.g., Full-time, Part-time",
        type: "text",
      },
    ],
  },
];

const OnboardingWizard = () => {
  const [currentStep, setCurrentStep] = useState(0);
  const [formData, setFormData] = useState({});
  const navigate = useNavigate();

  const handleNext = () => {
    if (currentStep < steps.length - 1) {
      setCurrentStep(currentStep + 1);
    } else {
      // Finish onboarding
      console.log("Onboarding data:", formData);
      navigate("/dashboard");
    }
  };

  const handlePrev = () => {
    if (currentStep > 0) {
      setCurrentStep(currentStep - 1);
    }
  };

  const handleChange = (e) => {
    setFormData({ ...formData, [e.target.name]: e.target.value });
  };

  const { icon, title, description, fields } = steps[currentStep];

  return (
    <div className="flex items-center justify-center min-h-screen p-4">
      <div className="w-full max-w-2xl">
        <div className="glass-card p-8 md:p-12 transform transition-all duration-500">
          <div className="flex flex-col items-center text-center mb-8">
            <div className="p-4 bg-neon-blue/10 rounded-full mb-4 border border-neon-blue/20 text-neon-blue">
              {icon}
            </div>
            <h1 className="text-3xl md:text-4xl font-bold gradient-text mb-2">
              {title}
            </h1>
            <p className="text-gray-300 max-w-md">{description}</p>
          </div>

          <form className="space-y-6">
            {fields.map((field) => (
              <input
                key={field.name}
                type={field.type}
                name={field.name}
                placeholder={field.placeholder}
                className="input-field"
                onChange={handleChange}
              />
            ))}
          </form>

          <div className="mt-10 flex justify-between items-center">
            <button
              onClick={handlePrev}
              className={`font-semibold text-gray-400 transition-opacity ${
                currentStep === 0
                  ? "opacity-0 cursor-default"
                  : "hover:text-white"
              }`}
              disabled={currentStep === 0}
            >
              Back
            </button>
            <div className="flex items-center space-x-2">
              {steps.map((_, index) => (
                <div
                  key={index}
                  className={`w-2 h-2 rounded-full transition-all ${
                    index === currentStep ? "bg-neon-blue w-6" : "bg-dark-600"
                  }`}
                />
              ))}
            </div>
            <button onClick={handleNext} className="neon-button group">
              <span className="flex items-center">
                {currentStep === steps.length - 1 ? "Finish" : "Next"}
                <FiChevronsRight className="ml-2 transform transition-transform group-hover:translate-x-1" />
              </span>
            </button>
          </div>
        </div>
      </div>
    </div>
  );
};

export default OnboardingWizard;
