import React, { useState } from "react";
import FilterSidebar from "../components/FilterSidebar";
import InternshipCard from "../components/InternshipCard";
import DetailsPanel from "../components/DetailsPanel";
import { FiSearch, FiX } from "react-icons/fi";

const dummyInternships = [
  {
    id: 1,
    title: "Frontend Developer Intern",
    company: "Stripe",
    logo: "https://logo.clearbit.com/stripe.com",
    location: "Remote",
    duration: "3 Months",
    stipend: "$5000/month",
    posted: "2d ago",
    skills: ["React", "TypeScript", "GraphQL"],
    description:
      "Work on Stripe's core UI team to build next-gen payment interfaces. You'll use cutting-edge tech and collaborate with world-class engineers.",
    match: 92,
  },
  {
    id: 2,
    title: "AI/ML Research Intern",
    company: "OpenAI",
    logo: "https://logo.clearbit.com/openai.com",
    location: "San Francisco, CA",
    duration: "6 Months",
    stipend: "$7000/month",
    posted: "5d ago",
    skills: ["Python", "PyTorch", "LLMs"],
    description:
      "Join the research team behind GPT-4. This role involves training large language models and exploring novel AI architectures.",
    match: 88,
  },
  {
    id: 3,
    title: "Cloud Infrastructure Intern",
    company: "Vercel",
    logo: "https://logo.clearbit.com/vercel.com",
    location: "Remote",
    duration: "3 Months",
    stipend: "$4500/month",
    posted: "1w ago",
    skills: ["AWS", "Go", "Kubernetes"],
    description:
      "Help build and scale the infrastructure that powers Next.js and Vercel. Experience with distributed systems is a plus.",
    match: 85,
  },
  {
    id: 4,
    title: "Product Design Intern",
    company: "Figma",
    logo: "https://logo.clearbit.com/figma.com",
    location: "New York, NY",
    duration: "4 Months",
    stipend: "$5500/month",
    posted: "3d ago",
    skills: ["UI/UX", "Figma", "Prototyping"],
    description:
      "Design beautiful and intuitive user experiences for the Figma editor. You'll work closely with product managers and engineers.",
    match: 78,
  },
  {
    id: 5,
    title: "Data Science Intern",
    company: "Netflix",
    logo: "https://logo.clearbit.com/netflix.com",
    location: "Los Gatos, CA",
    duration: "3 Months",
    stipend: "$6000/month",
    posted: "1d ago",
    skills: ["SQL", "Python", "Tableau"],
    description:
      "Analyze viewer data to inform content strategy. This role requires strong analytical and communication skills.",
    match: 95,
  },
];

const Dashboard = () => {
  const [selectedInternship, setSelectedInternship] = useState(
    dummyInternships[0]
  );
  const [searchTerm, setSearchTerm] = useState("");

  const filteredInternships = dummyInternships.filter(
    (internship) =>
      internship.title.toLowerCase().includes(searchTerm.toLowerCase()) ||
      internship.company.toLowerCase().includes(searchTerm.toLowerCase())
  );

  return (
    <div className="flex h-screen bg-dark-900 text-gray-200 font-sans">
      <FilterSidebar />

      <main className="flex-1 flex flex-col p-6 space-y-6 overflow-y-auto">
        {/* Header */}
        <header className="flex justify-between items-center">
          <div>
            <h1 className="text-3xl font-bold text-white">
              Find Your Internship
            </h1>
            <p className="text-gray-400">
              {filteredInternships.length} opportunities matching your profile
            </p>
          </div>
          <div className="relative w-full max-w-xs">
            <FiSearch className="absolute left-4 top-1/2 -translate-y-1/2 text-gray-400" />
            <input
              type="text"
              placeholder="Search by title or company..."
              value={searchTerm}
              onChange={(e) => setSearchTerm(e.target.value)}
              className="input-field pl-10"
            />
            {searchTerm && (
              <FiX
                className="absolute right-4 top-1/2 -translate-y-1/2 text-gray-400 cursor-pointer hover:text-white"
                onClick={() => setSearchTerm("")}
              />
            )}
          </div>
        </header>

        {/* Internship List */}
        <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6">
          {filteredInternships.map((internship) => (
            <InternshipCard
              key={internship.id}
              internship={internship}
              isSelected={selectedInternship?.id === internship.id}
              onSelect={() => setSelectedInternship(internship)}
            />
          ))}
        </div>
      </main>

      {selectedInternship && (
        <DetailsPanel
          internship={selectedInternship}
          onClose={() => setSelectedInternship(null)}
        />
      )}
    </div>
  );
};

export default Dashboard;
